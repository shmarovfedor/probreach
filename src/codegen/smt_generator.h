//
// Created by fedor on 17/12/26.
//

#ifndef PROBREACH_SMT_GENERATOR_H
#define PROBREACH_SMT_GENERATOR_H

#include "smt_formula.h"

class smt_generatort
{
public:
  void generate(
    const smt_formulat &smt_formula,
    std::ostream &out) const;

private:
  // main sections of an SMT formula
  void generate_declarations(
    const smt_formulat &smt_formula,
    std::ostream &out) const;

  void generate_flow_definitions(
    const smt_formulat &smt_formula,
    std::ostream &out) const;

  void generate_constraints(
    const smt_formulat &smt_formula,
    std::ostream &out) const;
  
  void generate_invariants(
    const smt_formulat &smt_formula,
    std::ostream &out) const;
  
  void generate_integrals(
    const smt_formulat &smt_formula,
    std::ostream &out) const;

  // helper methods
  void generate_declaration(
    const ssa_symbolt &symbol,
    std::ostream &out) const;

  void generate_flow_definition(
    const symbolt &name,
    const flowt &flow,
    std::ostream &out) const;

  void generate_integral(
      const odes_segmentt &segment,
      std::ostream &out) const;
  
  void generate_invariant(
      const invt_segmentt &segment,
      std::ostream &out) const;

  void generate(const exprt &expr, std::ostream &out) const;
  
  void generate_real_expr(const real_exprt &expr, std::ostream &out) const;
  void generate_bool_expr(const bool_exprt &expr, std::ostream &out) const;


};
#endif //PROBREACH_SMT_GENERATOR_H
