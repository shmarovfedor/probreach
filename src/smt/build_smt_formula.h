//
// Created by fedor on 18/12/26.
//

#ifndef PROBREACH_BUILD_SMT_FORMULA_H
#define PROBREACH_BUILD_SMT_FORMULA_H

#include "query.h"
#include "smt_formula.h"

class build_smt_formulat
{

public:
  void build(const queryt &query, smt_formulat &result);

private:
  void build_assign_segment(
      const assign_segmentt &segment,
      smt_formulat &result);

  void build_assign(
      const assignt &assign,
      smt_formulat &result);
  
  void build_guard_segment(
      const guard_segmentt &segment,
      smt_formulat &result);

  void build_invt_segment(
      const invt_segmentt &segment,
      smt_formulat &result);
  
  void build_odes_segment(
      const odes_segmentt &segment,
      smt_formulat &result);
};
#endif //PROBREACH_BUILD_SMT_FORMULA_H
