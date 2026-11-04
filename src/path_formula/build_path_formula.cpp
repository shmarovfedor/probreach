#include "build_path_formula.h"

void build_path_formulat::build(path_formulat &path_formula, tracet &trace)
{
  auto init = new guard_segmentt(&trace.get_init()->get_condition());
  path_formula.push(init);
  for (auto tr : trace)
  {
    auto odes = new odes_segmentt(
        std::move(tr->get_source()->get_flow().get_odes()),
        new symbolt("tmp_time_sym"));
    path_formula.push(odes);
    
    auto jump = new guard_segmentt(&tr->get_jump()->get_guard());
    path_formula.push(jump);

    auto reset = new assign_segmentt(
        std::move(tr->get_jump()->get_reset().get_assignments()));
    path_formula.push(reset);
  }
  auto final_odes = new odes_segmentt(
      std::move(trace.back()->get_target()->get_flow().get_odes()),
      new symbolt("tmp_time_sym"));
  path_formula.push(final_odes);

  auto goal = new guard_segmentt(&trace.get_goal()->get_condition());
  path_formula.push(goal);
}
