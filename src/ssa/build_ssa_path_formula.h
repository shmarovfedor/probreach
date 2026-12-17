//
// Created by fedor on 10/12/26.
//

#ifndef PROBREACH_BUILD_SSA_PATH_FORMULA_H
#define PROBREACH_BUILD_SSA_PATH_FORMULA_H

#include "ssa_path_formula.h"
#include "ssa_context.h"

class build_ssa_path_formulat
{
  friend class build_queryt;

private:
  ssa_contextt context;

  // Converting expressions
  std::unique_ptr<exprt> build_expr(const exprt &expr) const;

  std::unique_ptr<real_exprt> build_real_expr(const real_exprt &expr) const;
  std::unique_ptr<bool_exprt> build_bool_expr(const bool_exprt &expr) const;

  // Converting segments
  void build_segment(
    const path_segmentt &segment,
    ssa_path_formulat &result);

  void build_init_assign_segment(
    const init_assign_segmentt &segment,
    ssa_path_formulat &result);

  void build_reset_assign_segment(
    const reset_assign_segmentt &segment,
    ssa_path_formulat &result);

  void build_init_guard_segment(
    const init_guard_segmentt &segment,
    ssa_path_formulat &result);
  
  void build_jump_guard_segment(
    const jump_guard_segmentt &segment,
    ssa_path_formulat &result);
  
  void build_goal_guard_segment(
    const goal_guard_segmentt &segment,
    ssa_path_formulat &result);

  void build_invt_segment(
    const invt_segmentt &segment,
    ssa_path_formulat &result);

  void build_odes_segment(
    const odes_segmentt &segment,
    ssa_path_formulat &result);

public:
  void build(
      const path_formulat &path,
      ssa_path_formulat &result);
};
#endif //PROBREACH_BUILD_SSA_PATH_FORMULA_H
