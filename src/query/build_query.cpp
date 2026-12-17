#include "build_query.h"
#include "build_ssa_path_formula.h"

#include <iostream>

void build_queryt::build_goal_reachability(
    ssa_path_formulat &ssa_path_formula,
    queryt &result)
{
  build_ssa_path_formulat ssa_builder;
  for (auto &it : ssa_path_formula.get_segments())
  {
    ssa_builder.build_segment(*it, result.ssa_path_formula);
  }
  finalise(result);
}

void build_queryt::finalise(queryt &result)
{
  std::cout << "Finalising the query\n";
  for (auto &it : result.ssa_path_formula.get_segments())
  {
    if (auto ptr = dynamic_cast<assign_segmentt*>(it.get()))
    {
      for (auto &a : ptr->get_assignments())
      {
        auto ssa_sym = dynamic_cast<ssa_symbolt*>(&a->get_symbol());
        result.syms_declarations.insert(*ssa_sym);
      }
    }
    else if (auto ptr = dynamic_cast<odes_segmentt*>(it.get()))
    {
      // getting solution symbols
      for (auto &s : ptr->get_solution_symbols())
      {
        auto ssa_sym = dynamic_cast<ssa_symbolt*>(s.get());
        result.syms_declarations.insert(*ssa_sym);
      }
      // getting flow definitions
      result.flow_definitions.emplace(
          ptr->get_flow_id(),
          &ptr->get_mode()->get_flow());
    }
  }
}
