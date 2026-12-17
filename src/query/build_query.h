//
// Created by fedor on 17/12/26.
//

#ifndef PROBREACH_BUILD_QUERY_H
#define PROBREACH_BUILD_QUERY_H

#include "query.h"

class build_queryt
{

  // finalise: extract all SSA symbols and ODE definitions
  void finalise(queryt &query);

public:
  void build_goal_reachability(
      ssa_path_formulat &ssa_path_formula,
      queryt &result);

};
#endif //PROBREACH_BUILD_QUERY_H
