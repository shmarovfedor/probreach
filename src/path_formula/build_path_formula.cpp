#include <cassert>

#include "build_path_formula.h"

const symbolt build_path_formulat::default_time_symbol("!time");

std::unique_ptr<assignt> build_path_formulat::build_time_bounds(
    const modet *mode)
{
  return std::make_unique<assignt>(
      build_path_formulat::default_time_symbol.clone(),
      mode->get_time_domain().clone());
}

void build_path_formulat::build_init_assign_segment(
    path_formulat &path_formula,
    tracet &trace)
{
  // turning the symbol table into an initial assignment segment
  std::vector<std::unique_ptr<assignt>> init_assigns;
  for (auto it : sym_table)
  {
    if (auto ptr = dynamic_cast<const_declt*>(it.second))
    {
      auto assign = std::make_unique<assignt>(
          std::make_unique<symbolt>(ptr->get_symbol()),
          std::make_unique<numbert>(ptr->get_value()));
      init_assigns.push_back(std::move(assign));
    }
    else if (auto ptr = dynamic_cast<var_declt*>(it.second))
    {
      auto assign = std::make_unique<assignt>(
          std::make_unique<symbolt>(ptr->get_symbol()),
          std::make_unique<intervalt>(ptr->get_domain()));
      init_assigns.push_back(std::move(assign));
    }
      
    if (auto ptr = dynamic_cast<dist_declt*>(it.second))
    {
      distt &dist = ptr->get_dist();
      if (auto ptr2 = dynamic_cast<interval_distt*>(&dist))
      {
        auto assign = std::make_unique<assignt>(
          std::make_unique<symbolt>(ptr->get_symbol()),
          std::make_unique<interval_distt>(
            std::make_unique<intervalt>(
              std::make_unique<numbert>(ptr2->get_interval().get_left()),
              std::make_unique<numbert>(ptr2->get_interval().get_right()))));
        init_assigns.push_back(std::move(assign));
      }
      else if (auto ptr2 = dynamic_cast<uniform_distt*>(&dist))
      {
        auto assign = std::make_unique<assignt>(
          std::make_unique<symbolt>(ptr->get_symbol()),
          std::make_unique<uniform_distt>(
            std::make_unique<numbert>(ptr2->get_left()),
            std::make_unique<numbert>(ptr2->get_right())));
        init_assigns.push_back(std::move(assign));
      }
      else if (auto ptr2 = dynamic_cast<normal_distt*>(&dist))
      {
        auto assign = std::make_unique<assignt>(
          std::make_unique<symbolt>(ptr->get_symbol()),
          std::make_unique<normal_distt>(
            std::make_unique<numbert>(ptr2->get_mu()),
            std::make_unique<numbert>(ptr2->get_sigma())));
        init_assigns.push_back(std::move(assign));
      }
      else if (auto ptr2 = dynamic_cast<exp_distt*>(&dist))
      {
        auto assign = std::make_unique<assignt>(
          std::make_unique<symbolt>(ptr->get_symbol()),
          std::make_unique<exp_distt>(
            std::make_unique<numbert>(ptr2->get_lambda())));
        init_assigns.push_back(std::move(assign));
      }
      else if (auto ptr2 = dynamic_cast<discrete_distt*>(&dist))
      {
        auto assign = std::make_unique<assignt>(
          std::make_unique<symbolt>(ptr->get_symbol()),
          std::make_unique<discrete_distt>(std::move(ptr2->get_p_mass())));
        init_assigns.push_back(std::move(assign));
      }
    }
  }
  const modet* init_mode = dynamic_cast<const modet *>(
    sym_table.lookup(trace.get_init()->get_mode_id()));

  // create and assign a time variable
  init_assigns.push_back(build_time_bounds(init_mode));

  auto init_assign = std::make_unique<init_assign_segmentt>(
    init_mode,
    build_path_formulat::default_time_symbol.clone(),
    std::move(init_assigns));
  path_formula.push(std::move(init_assign));
}

void build_path_formulat::build_init_guard_segment(
    path_formulat &path_formula,
    tracet &trace)
{
  const modet* init_mode = dynamic_cast<const modet *>(
    sym_table.lookup(trace.get_init()->get_mode_id()));
  auto init = std::make_unique<init_guard_segmentt>(
    init_mode,
    build_path_formulat::default_time_symbol.clone(),
    trace.get_init()->get_condition().clone());

  path_formula.push(std::move(init));
}
  
void build_path_formulat::build_odes_segment(
    path_formulat &path_formula, 
    const modet *mode)
{
  std::vector<std::unique_ptr<symbolt>> initial_syms;
  std::vector<std::unique_ptr<symbolt>> solution_syms;
  for (auto &it : mode->get_flow().get_odes())
  {
    initial_syms.push_back(it->get_symbol().clone());
    solution_syms.push_back(it->get_symbol().clone());
  }

  auto odes_seg = std::make_unique<odes_segmentt>(
      mode,
      build_path_formulat::default_time_symbol.clone(),
      std::move(initial_syms),
      std::move(solution_syms));
  path_formula.push(std::move(odes_seg));
}
  
void build_path_formulat::build_invt_segment(
    path_formulat &path_formula, 
    const modet *mode)
{
  std::vector<std::unique_ptr<bool_exprt>> invt_exprs;
  // combining all invariants into a single expression (and expr_1, expr_2, ...)
  for (auto &it : mode->get_invariants())
    invt_exprs.push_back(it->get_condition().clone());

  auto new_invt_expr = std::make_unique<andt>(std::move(invt_exprs));

  auto invt = std::make_unique<invt_segmentt>(
    mode,
    build_path_formulat::default_time_symbol.clone(),
    std::move(new_invt_expr));
  path_formula.push(std::move(invt));
}

void build_path_formulat::build_jump_guard_segment(
    path_formulat &path_formula, 
    const transitiont *transition)
{
  auto jump = std::make_unique<jump_guard_segmentt>(
    transition->get_source(),
    build_path_formulat::default_time_symbol.clone(),
    transition->get_jump()->get_guard().clone());
  path_formula.push(std::move(jump));
}
  
void build_path_formulat::build_reset_assign_segment(
    path_formulat &path_formula, 
    const transitiont *transition)
{
  std::vector<std::unique_ptr<assignt>> reset_assigns;
  for (auto &it : transition->get_jump()->get_reset().get_assignments())
    reset_assigns.push_back(it->clone());
  
  // create and assign a time variable
  reset_assigns.push_back(build_time_bounds(transition->get_target()));
  
  auto reset = std::make_unique<reset_assign_segmentt>(
    transition->get_target(),
    build_path_formulat::default_time_symbol.clone(),
    std::move(reset_assigns));
  path_formula.push(std::move(reset));
}
  
void build_path_formulat::build_goal_guard_segment(
    path_formulat &path_formula, 
    tracet &trace)
{
  const modet* goal_mode = dynamic_cast<const modet *>(
    sym_table.lookup(trace.get_goal()->get_mode_id()));
  auto goal = std::make_unique<goal_guard_segmentt>(
    goal_mode,
    build_path_formulat::default_time_symbol.clone(),
    trace.get_goal()->get_condition().clone());
  path_formula.push(std::move(goal));
}

void build_path_formulat::build(path_formulat &path_formula, tracet &trace)
{
  build_init_assign_segment(path_formula, trace);
  build_init_guard_segment(path_formula, trace);
  
  for (auto tr : trace)
  {
    build_odes_segment(path_formula, tr->get_source());
    build_invt_segment(path_formula, tr->get_source());
    build_jump_guard_segment(path_formula, tr);
    build_reset_assign_segment(path_formula, tr);
  }
  
  const modet* goal_mode = dynamic_cast<const modet *>(
    sym_table.lookup(trace.get_goal()->get_mode_id()));

  build_odes_segment(path_formula, goal_mode);
  build_invt_segment(path_formula, goal_mode);
  build_goal_guard_segment(path_formula, trace);
}
