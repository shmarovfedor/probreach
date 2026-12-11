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
  
  virtual std::string get_type() const = 0;
};

/// This represents "init" expression, "goal" expression
/// and "jump" guard expression
class guard_segmentt : public path_segmentt
{
private:
  const bool_exprt &guard_expr;

public:
  guard_segmentt(const bool_exprt &guard_expr) : guard_expr(guard_expr)
  {
  }

  const bool_exprt &get_expr()
  {
    return guard_expr;
  }
  
  void print(std::ostream &out) const override
  {
    out << "; " << get_type() << "\n";
    out << guard_expr << "\n";
  }
};

class init_guard_segmentt : public guard_segmentt
{
public:
  init_guard_segmentt(const bool_exprt &guard_expr) : guard_segmentt(guard_expr)
  {
  }

  std::string get_type() const override
  {
    return "init_guard_segmentt";
  }
};

class goal_guard_segmentt : public guard_segmentt
{
public:
  goal_guard_segmentt(const bool_exprt &guard_expr) : guard_segmentt(guard_expr)
  {
  }
  
  std::string get_type() const override
  {
    return "goal_guard_segmentt";
  }
};

class jump_guard_segmentt : public guard_segmentt
{
public:
  jump_guard_segmentt(const bool_exprt &guard_expr) : guard_segmentt(guard_expr)
  {
  }
  
  std::string get_type() const override
  {
    return "jump_guard_segmentt";
  }
};

/// This represents initial assignments and reset assignments
class assign_segmentt : public path_segmentt
{
private:
  std::vector<std::unique_ptr<assignt>> assigns;

public:
  
  assign_segmentt(std::vector<std::unique_ptr<assignt>> assigns) : 
    assigns(std::move(assigns))
  {
  }

  std::vector<std::unique_ptr<assignt>> &get_assignments()
  {
    return assigns;
  }
  
  void print(std::ostream &out) const override
  {
    out << "; " << get_type() << "\n";
    for(auto &it : assigns)
      out << *it << "\n";
  }
};

class init_assign_segmentt : public assign_segmentt
{
public:
  init_assign_segmentt(std::vector<std::unique_ptr<assignt>> assigns)
    : assign_segmentt(std::move(assigns))
  {
  }
 
  std::string get_type() const override
  {
    return "init_assign_segmentt";
  }
};

class reset_assign_segmentt : public assign_segmentt
{
public:
  reset_assign_segmentt(std::vector<std::unique_ptr<assignt>> assigns)
    : assign_segmentt(std::move(assigns))
  {
  }
  
  std::string get_type() const override
  {
    return "reset_assign_segmentt";
  }
};

/// This represents mode ODEs
class odes_segmentt : public path_segmentt
{
private:
  std::vector<const odet *> odes;
  const symbolt &time_sym;
  const modet *mode;

public:
  odes_segmentt(std::vector<const odet *> odes, 
      const symbolt &time_sym, const modet *mode) : 
    odes(odes), time_sym(std::move(time_sym)), mode(mode)
  {
  }

  std::vector<const odet *> &get_odes()
  {
    return odes;
  }

  const symbolt &get_time_symbol()
  {
    return time_sym;
  }

  const modet &get_mode()
  {
    return *mode;
  }
  
  std::string get_type() const override
  {
    return "odes_segmentt";
  }
 
  void print(std::ostream &out) const override
  {
    out << "; " << get_type() << "\n";
    out << "[";
    for(auto &it : odes)
      out << it->get_symbol() << ", ";

    out << "] = flow(@" << mode->get_symbol() << " | " << time_sym << ")\n";
  }
};

/// This represents "invariant" expression
class invt_segmentt : public path_segmentt
{
private:
  const bool_exprt &invt_expr;
  const symbolt &time_sym;
  const modet *mode;

public:
  invt_segmentt(
      const bool_exprt &invt_expr, 
      const symbolt &time_sym, 
      const modet *mode)
    : invt_expr(invt_expr), time_sym(time_sym), mode(mode)
  {
  }

  const bool_exprt &get_expr()
  {
    return invt_expr;
  }

  const symbolt &get_time_symbol()
  {
    return time_sym;
  }
  
  std::string get_type() const override
  {
    return "invt_segmentt";
  }
  
  void print(std::ostream &out) const override
  {
    out << "; " << get_type() << "\n";
    out << "invariant(" << time_sym << " | " << invt_expr << ")\n";
  }
};

class path_formulat
{
private:
  std::vector<std::unique_ptr<path_segmentt>> segments;

public:
  path_formulat()
  {
  }

  const std::vector<std::unique_ptr<path_segmentt>> &get_segments() const
  {
    return segments;
  }

  void print(std::ostream &out) const
  {
    for(auto &it : segments)
      out << *it;
  }
  
  friend std::ostream &operator<<(std::ostream &os, const path_formulat &e)
  {
    e.print(os);
    return os;
  }

  void push(std::unique_ptr<path_segmentt> segment);

  void push(std::unique_ptr<assign_segmentt> segment);
  void push(std::unique_ptr<init_assign_segmentt> segment);
  void push(std::unique_ptr<reset_assign_segmentt> segment);

  void push(std::unique_ptr<guard_segmentt> segment);
  void push(std::unique_ptr<init_guard_segmentt> segment);
  void push(std::unique_ptr<jump_guard_segmentt> segment);
  void push(std::unique_ptr<goal_guard_segmentt> segment);

  void push(std::unique_ptr<invt_segmentt> segment);
  
  void push(std::unique_ptr<odes_segmentt> segment);
};
#endif //PROBREACH_PATH_FORMULA_H
