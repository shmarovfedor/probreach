//
// Created by fedor on 17/12/26.
//

#ifndef PROBREACH_SMT_GENERATOR_H
#define PROBREACH_SMT_GENERATOR_H

#include "query.h"

class smt_generatort
{
public:
  void generate(
    const queryt &query,
    std::ostream &out) const;

private:
  void generate_declarations(
    const queryt &query,
    std::ostream &out) const;

  void generate_flow_definitions(
    const queryt &query,
    std::ostream &out) const;

  void generate_path_formula(
    const queryt &query,
    std::ostream &out) const;

  void generate_declaration(
    const ssa_symbolt &symbol,
    std::ostream &out) const;

  void generate_flow_definition(
    const symbolt &name,
    const flowt &flow,
    std::ostream &out) const;
};
#endif //PROBREACH_SMT_GENERATOR_H
