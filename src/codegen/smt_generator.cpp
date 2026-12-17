#include "smt_generator.h"

void smt_generatort::generate(const queryt &query, std::ostream &out) const
{
  out << "; SMT formula begins\n";
  out << "; variables declarations\n";
  generate_declarations(query, out);
  out << "; odes definitions\n";
  generate_flow_definitions(query, out);
  out << "; path formula\n";
  out << "; SMT formula ends\n";
}
  
void smt_generatort::generate_declarations(
    const queryt &query,
    std::ostream &out) const
{
  for (auto &it : query.get_symbols_declarations())
  {
    generate_declaration(it, out);
    out << "\n";
  }
}
  
void smt_generatort::generate_declaration(
    const ssa_symbolt &symbol,
    std::ostream &out) const
{
  out << "(declare-fun " << symbol << " () Real)";
}
  
void smt_generatort::generate_flow_definitions(
    const queryt &query,
    std::ostream &out) const
{
  for (auto &it : query.get_flow_definitions())
  {
    generate_flow_definition(it.first, *it.second, out);
    out << "\n";
  }
}

void smt_generatort::generate_flow_definition(
    const symbolt &name,
    const flowt &flow,
    std::ostream &out) const
{
  out << "(define-ode " << name << " (";
  for (auto &ode : flow.get_odes())
  {
    // need to generate SMT for RHS here as well
    out << "(= d/dt[" << ode->get_symbol() << "] " << ode->get_rhs() << ")";
  }
  out << ")";
}
