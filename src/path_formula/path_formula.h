//
// Created by fedor on 29/10/26.
//
// This represents path formula semantics. Each path formula is a sequence
// of path segments. Each path segment is basically a container for the 
// for a particular model block (e.g. jump guard, jump reset, etc.)
//
//
#ifndef PROBREACH_PATH_FORMULA_H
#define PROBREACH_PATH_FORMULA_H

#include "ast.h"



class path_segmentt
{
public:
  virtual ~path_segmentt() = default;
  virtual void print(std::ostream &out) const = 0;
  
  friend std::ostream &operator<<(std::ostream &os, const path_segmentt &e)
  {
    e.print(os);
    return os;
  }
};

/// This represents "init" expression, "goal" expression
/// and "jump" guard expression
class guard_segmentt : public path_segmentt
{
private:
  bool_exprt *guard_expr = nullptr;

public:
  guard_segmentt(bool_exprt *guard_expr) : guard_expr(guard_expr)
  {
  }

  bool_exprt* get_expr()
  {
    return guard_expr;
  }
  
  void print(std::ostream &out) const override
  {
    out << "; guard segment\n";
    out << *guard_expr << "\n";
  }
};

class init_guard_segmentt : public guard_segmentt
{
};

class goal_guard_segmentt : public guard_segmentt
{
};

class jump_guard_segmentt : public guard_segmentt
{
};

/// This represents initial assignments and reset assignments
class assign_segmentt : public path_segmentt
{
private:
  std::vector<assignt *> assigns;

public:
  assign_segmentt(std::vector<assignt *> assigns) : assigns(assigns)
  {
  }

  assign_segmentt(std::vector<std::unique_ptr<assignt>>&& assigns)
  {
    for(auto &it : assigns)
      this->assigns.push_back(it.get());
  }

  std::vector<assignt *> get_assignments()
  {
    return assigns;
  }
  
  void print(std::ostream &out) const override
  {
    out << "; assign segment\n";
    for(auto it : assigns)
      out << *it << "\n";
  }
};

class init_assign_segmentt : public assign_segmentt
{
};

class reset_assign_segmentt : public assign_segmentt
{
};

/// This represents mode ODEs
class odes_segmentt : public path_segmentt
{
private:
  std::vector<odet *> odes;
  symbolt *time_sym;

public:
  odes_segmentt(std::vector<odet *> odes, symbolt *time_sym) : 
    odes(odes), time_sym(time_sym)
  {
  }

  odes_segmentt(std::vector<std::unique_ptr<odet>>&& odes, symbolt* time_sym)
  {
    for(auto &it : odes)
      this->odes.push_back(it.get());

    this->time_sym = time_sym;
  }
  
  std::vector<odet *> get_odes()
  {
    return odes;
  }

  symbolt* get_time_symbol()
  {
    return time_sym;
  }
  
  void print(std::ostream &out) const override
  {
    out << "; odes segment\n";
    for(auto it : odes)
      out << "d[" << it->get_symbol() << "]/d[" << *time_sym << "] = "
        << it->get_rhs() << "\n";
  }
};

/// This represents "invariant" expression
class invt_segmentt : public path_segmentt
{
private:
  bool_exprt *invt_expr;
  symbolt *time_sym;

public:
  invt_segmentt(bool_exprt *invt_expr, symbolt *time_sym)
    : invt_expr(invt_expr), time_sym(time_sym)
  {
  }

  bool_exprt* get_expr()
  {
    return invt_expr;
  }

  symbolt* get_time_symbol()
  {
    return time_sym;
  }
  
  void print(std::ostream &out) const override
  {
    out << "; invariant segment\n";
    out << "forallt(" << *time_sym << " | " << *invt_expr << ")\n";
  }
};

class path_formulat
{
private:
  std::vector<path_segmentt*> segments;

public:
  path_formulat()
  {
  }

  void push(path_segmentt *segment);
  
  void print(std::ostream &out) const
  {
    for(auto it : segments)
      out << *it;
  }
  
  friend std::ostream &operator<<(std::ostream &os, const path_formulat &e)
  {
    e.print(os);
    return os;
  }
};
#endif //PROBREACH_PATH_FORMULA_H
