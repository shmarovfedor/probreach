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
private:
  const modet* mode;
  std::unique_ptr<symbolt> time_sym;

public:

  path_segmentt(const modet *mode, std::unique_ptr<symbolt> time_sym) 
    : mode(mode), time_sym(std::move(time_sym))
  {
  }

  const modet* get_mode() const
  {
    return mode;
  }

  const symbolt &get_time_symbol() const
  {
    return *time_sym;
  }

  virtual ~path_segmentt() = default;
  virtual void print(std::ostream &out) const = 0;
  virtual std::unique_ptr<path_segmentt> clone() const = 0;
  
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
  std::unique_ptr<bool_exprt> guard_expr;

public:
  guard_segmentt(
      const modet *mode, 
      std::unique_ptr<symbolt> time_sym, 
      std::unique_ptr<bool_exprt> guard_expr) 
    : 
    path_segmentt(mode, std::move(time_sym)), 
    guard_expr(std::move(guard_expr))
  {
  }

  const bool_exprt &get_expr() const
  {
    return *guard_expr;
  }

  void print(std::ostream &out) const override
  {
    out << "; " << get_type() << " over " << get_time_symbol() << "\n";
    out << *guard_expr << "\n";
    out << "-------------------------\n";
    out << "            |\n";
    out << "            V\n";
    out << "-------------------------\n";
  }
};

class init_guard_segmentt : public guard_segmentt
{
public:
  init_guard_segmentt(
      const modet *mode, 
      std::unique_ptr<symbolt> time_sym, 
      std::unique_ptr<bool_exprt> guard_expr) 
    : guard_segmentt(mode, std::move(time_sym), std::move(guard_expr))
  {
  }
  
  std::unique_ptr<path_segmentt> clone() const override
  {
    return std::make_unique<init_guard_segmentt>(
        get_mode(),
        get_time_symbol().clone(),
        get_expr().clone());
  }

  std::string get_type() const override
  {
    return "init_guard_segmentt";
  }
};

class goal_guard_segmentt : public guard_segmentt
{
public:
  goal_guard_segmentt(
      const modet *mode, 
      std::unique_ptr<symbolt> time_sym, 
      std::unique_ptr<bool_exprt> guard_expr) 
    : guard_segmentt(mode, std::move(time_sym), std::move(guard_expr))
  {
  }
  
  std::unique_ptr<path_segmentt> clone() const override
  {
    return std::make_unique<goal_guard_segmentt>(
        get_mode(),
        get_time_symbol().clone(),
        get_expr().clone());
  }
  
  std::string get_type() const override
  {
    return "goal_guard_segmentt";
  }
};

class jump_guard_segmentt : public guard_segmentt
{
public:
  jump_guard_segmentt(
      const modet *mode, 
      std::unique_ptr<symbolt> time_sym, 
      std::unique_ptr<bool_exprt> guard_expr) 
    : guard_segmentt(mode, std::move(time_sym), std::move(guard_expr))
  {
  }
  
  std::unique_ptr<path_segmentt> clone() const override
  {
    return std::make_unique<jump_guard_segmentt>(
        get_mode(),
        get_time_symbol().clone(),
        get_expr().clone());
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
  
  assign_segmentt(
      const modet *mode, 
      std::unique_ptr<symbolt> time_sym, 
      std::vector<std::unique_ptr<assignt>> assigns)
    : path_segmentt(mode, std::move(time_sym)), assigns(std::move(assigns))
  {
  }

  const std::vector<std::unique_ptr<assignt>> &get_assignments() const
  {
    return assigns;
  }
  
  void print(std::ostream &out) const override
  {
    out << "; " << get_type() << " over " << get_time_symbol() << "\n";
    for(auto &it : assigns)
      out << *it << "\n";
  }
};

class init_assign_segmentt : public assign_segmentt
{
public:
  init_assign_segmentt(
      const modet *mode, 
      std::unique_ptr<symbolt> time_sym, 
      std::vector<std::unique_ptr<assignt>> assigns)
    : assign_segmentt(mode, std::move(time_sym), std::move(assigns))
  {
  }
  
  std::unique_ptr<path_segmentt> clone() const override
  {
    std::vector<std::unique_ptr<assignt>> new_assigns;
    for (auto &it : get_assignments())
      new_assigns.push_back(it->clone());
    
    return std::make_unique<init_assign_segmentt>(
        get_mode(),
        get_time_symbol().clone(),
        std::move(new_assigns));
  }
 
  std::string get_type() const override
  {
    return "init_assign_segmentt";
  }
};

class reset_assign_segmentt : public assign_segmentt
{
public:
  reset_assign_segmentt(
      const modet *mode, 
      std::unique_ptr<symbolt> time_sym, 
      std::vector<std::unique_ptr<assignt>> assigns)
    : assign_segmentt(mode, std::move(time_sym), std::move(assigns))
  {
  }
  
  std::unique_ptr<path_segmentt> clone() const override
  {
    std::vector<std::unique_ptr<assignt>> new_assigns;
    for (auto &it : get_assignments())
      new_assigns.push_back(it->clone());
    
    return std::make_unique<reset_assign_segmentt>(
        get_mode(),
        get_time_symbol().clone(),
        std::move(new_assigns));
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
  std::vector<std::unique_ptr<symbolt>> initial_syms;
  std::vector<std::unique_ptr<symbolt>> solution_syms;
  std::unique_ptr<symbolt> flow_id;

public:
  odes_segmentt(
      const modet *mode, 
      std::unique_ptr<symbolt> time_sym, 
      std::vector<std::unique_ptr<symbolt>> initial_syms,
      std::vector<std::unique_ptr<symbolt>> solution_syms) 
    : 
      path_segmentt(mode, std::move(time_sym)), 
      initial_syms(std::move(initial_syms)),
      solution_syms(std::move(solution_syms))
  {
    flow_id = std::make_unique<symbolt>(
        "flow@" + get_mode()->get_symbol().get_value());
  }
  
  std::unique_ptr<path_segmentt> clone() const override
  {
    std::vector<std::unique_ptr<symbolt>> new_initial_syms;
    std::vector<std::unique_ptr<symbolt>> new_solution_syms;

    for (auto &it : initial_syms)
      new_initial_syms.push_back(it->clone());
    
    for (auto &it : solution_syms)
      new_solution_syms.push_back(it->clone());

    return std::make_unique<odes_segmentt>(
        get_mode(),
        get_time_symbol().clone(),
        std::move(new_initial_syms),
        std::move(new_solution_syms));
  }

  const std::vector<std::unique_ptr<symbolt>> &get_initial_symbols() const
  {
    return initial_syms;
  }

  const symbolt &get_flow_id() const
  {
    return *flow_id;
  }

  const std::vector<std::unique_ptr<symbolt>> &get_solution_symbols() const
  {
    return solution_syms;
  }

  std::string get_type() const override
  {
    return "odes_segmentt";
  }
 
  void print(std::ostream &out) const override
  {
    out << "; " << get_type() << " over " << get_time_symbol() << "\n";
    
    for (size_t i = 0; i < initial_syms.size(); ++i)
    {
      out << "[" << *solution_syms[i] << ", ";
      out << *initial_syms[i] << "] : " << *flow_id << "\n";
    }
  }
};

/// This represents "invariant" expression
class invt_segmentt : public path_segmentt
{
private:
  std::unique_ptr<bool_exprt> invt_expr;

public:
  invt_segmentt(
      const modet *mode,
      std::unique_ptr<symbolt> time_sym, 
      std::unique_ptr<bool_exprt> invt_expr)
    : path_segmentt(mode, std::move(time_sym)), 
    invt_expr(std::move(invt_expr))
  {
  }

  std::unique_ptr<path_segmentt> clone() const override
  {
    return std::make_unique<invt_segmentt>(
        get_mode(),
        get_time_symbol().clone(),
        invt_expr->clone());
  }

  const bool_exprt &get_expr() const
  {
    return *invt_expr;
  }
  
  std::string get_type() const override
  {
    return "invt_segmentt";
  }
  
  void print(std::ostream &out) const override
  {
    out << "; " << get_type() << " over " << get_time_symbol() << "\n";
    out << "forall_t(" << *invt_expr << ") @ " 
      << get_mode()->get_symbol() << "\n";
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
