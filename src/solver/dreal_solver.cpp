//
// Created by fedor on 26/02/16.
//

#include <fstream>
#include <stdexcept>
#include <sstream>
#include <chrono>
#include <csignal>
#include <stdexcept>
#include <string>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <fcntl.h>

#include "dreal_solver.h"
#include "box.h"

using namespace std;

const vector<string> SAT_ANSWERS = {"sat", "delta-sat"};
const vector<string> UNSAT_ANSWERS = {"unsat"};
const vector<string> UNKNOWN_ANSWERS = {"unknown"};

resultt parse_output(std::string output)
{
  fstream output_file;
  output_file.open(output.c_str());
  if (!output_file.is_open())
  {
    stringstream s;
    s << "Problem opening the file " << output;
    throw runtime_error(s.str());
  }

  // getting the last line of the file
  string last_line, line;
  while (getline(output_file, line))
  {
    last_line = line;
  }
  output_file.close();
  // analyzing the last line of the output
  string res;
  unsigned long pos = last_line.find_first_of(" ");
  if (pos != string::npos)
  {
    res = last_line.substr(0, pos);
  }
  else
  {
    res = last_line;
  }
  // converting the string to lower case
  std::transform(res.begin(), res.end(), res.begin(),
      [](unsigned char c) { return std::tolower(c); });
  resultt result;
  // checking if the output line is a sat answer
  if (find(SAT_ANSWERS.begin(), SAT_ANSWERS.end(), res) != SAT_ANSWERS.end())
  {
    return resultt::SAT;
  }
  else if (
    find(UNSAT_ANSWERS.begin(), UNSAT_ANSWERS.end(), res) !=
    UNSAT_ANSWERS.end())
  // checking if the output line is an unsat answer
  {
    return resultt::UNSAT;
  }
  else if (
    find(UNKNOWN_ANSWERS.begin(), UNKNOWN_ANSWERS.end(), res) !=
    UNKNOWN_ANSWERS.end())
  // unknown answer
  {
    return resultt::UNKNOWN;
  }
  // unrecognized answer
  else
  {
    return resultt::ERROR;
  }
}

solver_resultt dreal_solvert::solve(
    const std::string &file_path,
    const std::string &args,
    double timeout) const
{
  const std::string output_file = file_path + ".output";

  auto start = std::chrono::steady_clock::now();

  pid_t pid = fork();
  if(pid < 0)
    throw std::runtime_error("fork() failed");

  // child
  if(pid == 0)
  {
    int fd = ::open(output_file.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644);
    
    if(fd < 0)
      _exit(127);
    
    dup2(fd, STDOUT_FILENO);
    close(fd);

    // build argv as strings now
    std::vector<std::string> argv_strings;
    argv_strings.push_back(get_bin_path());
    // collect all white-space separated tokens in "args" string
    std::istringstream iss(args);
    std::string arg;
    while(iss >> arg)
      argv_strings.push_back(arg);
    
    // last argument is the path to the file with the formula
    argv_strings.push_back(file_path);

    // build argv in the correct format for "execvp"
    std::vector<char *> argv;
    for (auto &arg : argv_strings)
      argv.push_back(const_cast<char *>(arg.c_str()));
    argv.push_back(nullptr);
    
    execvp(argv[0], argv.data());
    // exec only returns on error
    _exit(127);
  }

  // parent is waiting for the child process to finish
  // or kill it if the timeout is reached
  int status = 0;
  bool timed_out = false;
  size_t delay = 1000;

  while(true)
  {
    pid_t pid_res = waitpid(pid, &status, WNOHANG);

    if(pid_res == pid)
      break;

    if(pid_res < 0)
      throw std::runtime_error("waitpid() failed");

    auto elapsed = std::chrono::steady_clock::now() - start;

    if(timeout > 0 && std::chrono::duration<double>(elapsed).count() >= timeout)
    {
      timed_out = true;
      kill(pid, SIGKILL);
      waitpid(pid, &status, 0);
      break;
    }

    // delay before checking again
    usleep(delay);
  }

  auto end = std::chrono::steady_clock::now();

  double cpu_time_seconds =
      std::chrono::duration<double>(end - start).count();

  int exit_code = -1;

  if(WIFEXITED(status))
      exit_code = WEXITSTATUS(status);
  else if(WIFSIGNALED(status))
      exit_code = 128 + WTERMSIG(status);

  if(timed_out)
  {
    return solver_resultt(resultt::TIMEOUT, cpu_time_seconds, exit_code);
  }

  if(exit_code != 0)
  {
    return solver_resultt(resultt::ERROR, cpu_time_seconds, exit_code);
  }

  resultt result = parse_output(output_file);

  return solver_resultt(result, cpu_time_seconds, exit_code);
}

solver_resultt dreal_solvert::solve2(
    const std::string &file_path, 
    const std::string &args) const
{
  stringstream s;
  s << get_bin_path() << " " 
    << args << " " 
    << file_path << " > " 
    << file_path << ".output";

  auto start = std::chrono::steady_clock::now(); 
  int exit_code = system(s.str().c_str());
  auto end = std::chrono::steady_clock::now(); 
  
  double cpu_time_seconds = std::chrono::duration<double>(end - start).count();

  if (exit_code != 0)
  {
    stringstream e;
    e << "Unexpected problem running: " << s.str();
    throw runtime_error(e.str());
  }
  
  resultt result = parse_output(file_path + ".output");

  return solver_resultt(result, cpu_time_seconds, exit_code);
}







