#include "build_path_formula.h"
#include <iostream>

time_declt* get_time_var_at(symbol_tablet &sym_table, symbolt mode_id)
{
  for (auto it : sym_table)
  {
    if (auto ptr = dynamic_cast<time_declt*>(it.second))
    {
      if (ptr->get_mode_id() == mode_id)
        return ptr;
    }
  }
  return nullptr;
}

void build_path_formulat::build(
    path_formulat &path_formula, 
    tracet &trace,
    symbol_tablet &sym_table)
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
  auto init_assign = std::make_unique<init_assign_segmentt>(
      std::move(init_assigns));
  path_formula.push(std::move(init_assign));

  auto init = std::make_unique<init_guard_segmentt>(trace.get_init()->get_condition());
  path_formula.push(std::move(init));
  for (auto tr : trace)
  {
    auto time_var_decl = get_time_var_at(sym_table, 
        tr->get_source()->get_symbol());
    std::vector<const odet*> odes;
    for (auto &it : tr->get_source()->get_flow().get_odes())
      odes.push_back(it.get());
    
    auto odes_seg = std::make_unique<odes_segmentt>(
        odes,
        std::make_unique<symbolt>(time_var_decl->get_symbol().get_value()));
    path_formula.push(std::move(odes_seg));
    
    auto jump = std::make_unique<jump_guard_segmentt>(tr->get_jump()->get_guard());
    path_formula.push(std::move(jump));

    std::vector<std::unique_ptr<assignt>> reset_assigns;
    for (auto &it : tr->get_jump()->get_reset().get_assignments())
      reset_assigns.push_back(it->clone());
    auto reset = std::make_unique<reset_assign_segmentt>(
        std::move(reset_assigns));
    path_formula.push(std::move(reset));
  }
  auto final_time_var_decl = get_time_var_at(sym_table, 
      trace.back()->get_target()->get_symbol());
  
  std::vector<const odet*> final_odes;
  for (auto &it : trace.back()->get_target()->get_flow().get_odes())
    final_odes.push_back(it.get());
   
  auto final_odes_seg = std::make_unique<odes_segmentt>(
      final_odes,
      std::make_unique<symbolt>(final_time_var_decl->get_symbol().get_value()));
  path_formula.push(std::move(final_odes_seg));

  auto goal = std::make_unique<goal_guard_segmentt>(trace.get_goal()->get_condition());
  path_formula.push(std::move(goal));
}
