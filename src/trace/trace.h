//
// Created by fedor on 23/10/26.
//
#ifndef PROBREACH_TRACE_H
#define PROBREACH_TRACE_H

#include <vector>

#include "ast.h"
#include "transition_graph.h"

class tracet
{
private:
  cond_statet *init = nullptr;
  cond_statet *goal = nullptr;
  std::vector<const transitiont*> transitions;

public:
  tracet()
  {
  }

  void set_init(cond_statet *init)
  {
    this->init = init;
  }

  cond_statet *get_init()
  {
    return this->init;
  }

  void set_goal(cond_statet *goal)
  {
    this->goal = goal;
  }

  cond_statet *get_goal()
  {
    return this->goal;
  }

  void push_transition(const transitiont *transition)
  {
    transitions.push_back(transition);
  }

  void pop_transition()
  {
    transitions.pop_back();
  }

  size_t get_depth()
  {
    return transitions.size();
  }

  const transitiont* at(size_t idx)
  {
    return transitions.at(idx);
  }

  bool empty() const
  {
    return transitions.empty();
  }

  const size_t size()
  {
    return transitions.size();
  }

  const transitiont* back()
  {
    return transitions.back();
  }
  
  const transitiont* front()
  {
    return transitions.front();
  }
  
  using iterator = std::vector<const transitiont*>::iterator;
  using const_iterator = std::vector<const transitiont*>::const_iterator;
  
  iterator begin() { return transitions.begin(); }
  iterator end() { return transitions.end(); }

  const_iterator begin() const { return transitions.begin(); }
  const_iterator end() const { return transitions.end(); }

  const_iterator cbegin() const { return transitions.cbegin(); }
  const_iterator cend() const { return transitions.cend(); }

  void print(std::ostream &out) const
  {
    out << *init << "\n";
    out << "    |\n";
    out << "    v\n";
    if (empty())
    {
      out << "   [X]\n";
      out << "    |\n";
      out << "    v\n";
      out << *goal << "\n";
    }
    else
    {
      for(auto &it : transitions)
      {
        out << "    " << *it << "\n";
        out << "    |\n";
        out << "    v\n";
      }
      out << *goal << "\n";
    }
  }

  friend std::ostream &operator<<(std::ostream &os, const tracet &e)
  {
    e.print(os);
    return os;
  }
};

#endif //PROBREACH_TRACE_H
