#include "smt_generator.h"

void smt_generatort::generate(const smt_formulat &smt_formula, std::ostream &out) const
{
  out << "; SMT formula begins\n";
  out << "(set-logic QF_NRA_ODE)\n";
  out << "; variables declarations\n";
  generate_declarations(smt_formula, out);
  out << "; odes definitions\n";
  generate_flow_definitions(smt_formula, out);
  out << "; integrals\n";
  generate_integrals(smt_formula, out);
  out << "; invariants\n";
  generate_invariants(smt_formula, out);
  out << "; constraints\n";
  generate_constraints(smt_formula, out);
  out << "(check-sat)\n";
  out << "(exit)\n";
  out << "; SMT formula ends\n";
}
  
void smt_generatort::generate_declarations(
    const smt_formulat &smt_formula,
    std::ostream &out) const
{
  for (auto &it : smt_formula.get_symbols_declarations())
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
    const smt_formulat &smt_formula,
    std::ostream &out) const
{
  for (auto &it : smt_formula.get_flow_definitions())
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
    out << "(= d/dt[" << ode->get_symbol() << "] ";
    generate(ode->get_rhs(), out);
    out << ")";
  }
  out << ")";
}

void smt_generatort::generate_constraints(
    const smt_formulat &smt_formula,
    std::ostream &out) const
{
  for (auto &it : smt_formula.get_constraints())
  {
    out << "(assert ";
    generate(*it, out);
    out << ")\n";
  }
}
  
void smt_generatort::generate_invariants(
    const smt_formulat &smt_formula,
    std::ostream &out) const
{
  for (auto &it : smt_formula.get_invariants())
  {
    if (auto ptr = dynamic_cast<const invt_segmentt*>(it.get()))
    {
      generate_invariant(*ptr, out);
    }
    else
    {
      throw std::runtime_error("Expected a path segment of type invt_segmentt");
    }
  }
}

void smt_generatort::generate_invariant(
    const invt_segmentt &segment,
    std::ostream &out) const
{
  out << "(assert (forall_t ";
  // this is supposed to be a mode id or flow id or possibly ignored; 
  // leaving it 0 for now
  out << "0 ";
  out << "[0.0 " << segment.get_time_symbol() << "] ";
  generate(segment.get_expr(), out);
  out << "))\n";
}

void smt_generatort::generate_integrals(
    const smt_formulat &smt_formula,
    std::ostream &out) const
{
  for (auto &it : smt_formula.get_integrals())
  {
    if (auto ptr = dynamic_cast<const odes_segmentt*>(it.get()))
    {
      generate_integral(*ptr, out);
    }
    else
    {
      throw std::runtime_error("Expected a path segment of type odes_segmentt");
    }
  }
}

void smt_generatort::generate_integral(
    const odes_segmentt &segment,
    std::ostream &out) const
{
  out << "(assert (= [";
  auto &sol_symbols = segment.get_solution_symbols();
  for (size_t i = 0; i < sol_symbols.size() - 1; ++i)
  {
    out << *sol_symbols[i] << ", ";
  }
  out << *sol_symbols.back() << "] ";
  out << "(integral 0.0 " << segment.get_time_symbol() << " [";
  auto &init_symbols = segment.get_initial_symbols();
  for (size_t i = 0; i < init_symbols.size() - 1; ++i)
  {
    out << *init_symbols[i] << ", ";
  }
  out << *init_symbols.back() << "] ";
  out << segment.get_flow_id() << ")";
  out << "))\n";
}

void smt_generatort::generate(
    const exprt &expr,
    std::ostream &out) const
{
  if(auto ptr = dynamic_cast<const real_exprt*>(&expr))
  {
    generate_real_expr(*ptr, out);
  }
  else if(auto ptr = dynamic_cast<const bool_exprt*>(&expr))
  {
    generate_bool_expr(*ptr, out);
  }
  else
  {
    throw std::runtime_error("Unknown expression type");
  }
}

void smt_generatort::generate_real_expr(
    const real_exprt &expr,
    std::ostream &out) const
{
  if (auto ptr = dynamic_cast<const symbol_exprt*>(&expr))
  {
    out << *ptr;
  }
  else if (auto ptr = dynamic_cast<const numbert*>(&expr))
  {
    out << *ptr;
  }
  else if (auto ptr = dynamic_cast<const plust*>(&expr))
  {
    out << "(+ ";
    generate_real_expr(ptr->get_value(), out);
    out << ")";
  }
  else if (auto ptr = dynamic_cast<const minust*>(&expr))
  {
    out << "(- ";
    generate_real_expr(ptr->get_value(), out);
    out << ")";
  }
  else if (auto ptr = dynamic_cast<const addt*>(&expr))
  {
    out << "(+ ";
    generate_real_expr(ptr->get_left(), out);
    out << " ";
    generate_real_expr(ptr->get_right(), out);
    out << ")";
  }
  else if (auto ptr = dynamic_cast<const subt*>(&expr))
  {
    out << "(- ";
    generate_real_expr(ptr->get_left(), out);
    out << " ";
    generate_real_expr(ptr->get_right(), out);
    out << ")";
  }
  else if (auto ptr = dynamic_cast<const mult*>(&expr))
  {
    out << "(* ";
    generate_real_expr(ptr->get_left(), out);
    out << " ";
    generate_real_expr(ptr->get_right(), out);
    out << ")";
  }
  else if (auto ptr = dynamic_cast<const divt*>(&expr))
  {
    out << "(/ ";
    generate_real_expr(ptr->get_left(), out);
    out << " ";
    generate_real_expr(ptr->get_right(), out);
    out << ")";
  }
  else if (auto ptr = dynamic_cast<const powt*>(&expr))
  {
    out << "(^ ";
    generate_real_expr(ptr->get_left(), out);
    out << " ";
    generate_real_expr(ptr->get_right(), out);
    out << ")";
  }
  else if (auto ptr = dynamic_cast<const sqrtt*>(&expr))
  {
    out << "(^ ";
    generate_real_expr(ptr->get_value(), out);
    out << " 0.5)";
  }
  else if (auto ptr = dynamic_cast<const abst*>(&expr))
  {
    out << "(abs ";
    generate_real_expr(ptr->get_value(), out);
    out << ")";
  }
  else if (auto ptr = dynamic_cast<const sint*>(&expr))
  {
    out << "(sin ";
    generate_real_expr(ptr->get_value(), out);
    out << ")";
  }
  else if (auto ptr = dynamic_cast<const cost*>(&expr))
  {
    out << "(cos ";
    generate_real_expr(ptr->get_value(), out);
    out << ")";
  }
  else if (auto ptr = dynamic_cast<const tant*>(&expr))
  {
    out << "(tan ";
    generate_real_expr(ptr->get_value(), out);
    out << ")";
  }
  else if (auto ptr = dynamic_cast<const asint*>(&expr))
  {
    out << "(asin ";
    generate_real_expr(ptr->get_value(), out);
    out << ")";
  }
  else if (auto ptr = dynamic_cast<const acost*>(&expr))
  {
    out << "(acos ";
    generate_real_expr(ptr->get_value(), out);
    out << ")";
  }
  else if (auto ptr = dynamic_cast<const atant*>(&expr))
  {
    out << "(atan ";
    generate_real_expr(ptr->get_value(), out);
    out << ")";
  }
  else if (auto ptr = dynamic_cast<const expt*>(&expr))
  {
    out << "(exp ";
    generate_real_expr(ptr->get_value(), out);
    out << ")";
  }
  else if (auto ptr = dynamic_cast<const logt*>(&expr))
  {
    out << "(log ";
    generate_real_expr(ptr->get_value(), out);
    out << ")";
  }
  else
  {
    std::stringstream s;
    s << "Unexpected real_exprt: " << expr << "\n";
    throw std::runtime_error(s.str());
  }
}

void smt_generatort::generate_bool_expr(
    const bool_exprt &expr,
    std::ostream &out) const
{
  if (auto ptr = dynamic_cast<const greater_thant*>(&expr))
  {
    out << "(> ";
    generate_real_expr(ptr->get_left(), out);
    out << " ";
    generate_real_expr(ptr->get_right(), out);
    out << ")";
  }
  else if (auto ptr = dynamic_cast<const less_thant*>(&expr))
  {
    out << "(< ";
    generate_real_expr(ptr->get_left(), out);
    out << " ";
    generate_real_expr(ptr->get_right(), out);
    out << ")";
  }
  else if (auto ptr = dynamic_cast<const greater_equalt*>(&expr))
  {
    out << "(>= ";
    generate_real_expr(ptr->get_left(), out);
    out << " ";
    generate_real_expr(ptr->get_right(), out);
    out << ")";
  }
  else if (auto ptr = dynamic_cast<const less_equalt*>(&expr))
  {
    out << "(<= ";
    generate_real_expr(ptr->get_left(), out);
    out << " ";
    generate_real_expr(ptr->get_right(), out);
    out << ")";
  }
  else if (auto ptr = dynamic_cast<const equalt*>(&expr))
  {
    out << "(= ";
    generate_real_expr(ptr->get_left(), out);
    out << " ";
    generate_real_expr(ptr->get_right(), out);
    out << ")";
  }
  else if (auto ptr = dynamic_cast<const not_equalt*>(&expr))
  {
    out << "(not (= ";
    generate_real_expr(ptr->get_left(), out);
    out << " ";
    generate_real_expr(ptr->get_right(), out);
    out << "))";
  }
  else if (auto ptr = dynamic_cast<const nott*>(&expr))
  {
    out << "(not ";
    generate_bool_expr(ptr->get_value(), out);
    out << ")";
  }
  else if (auto ptr = dynamic_cast<const implyt*>(&expr))
  {
    out << "(=> ";
    generate_bool_expr(ptr->get_left(), out);
    out << " ";
    generate_bool_expr(ptr->get_right(), out);
    out << ")";
  }
  else if (auto ptr = dynamic_cast<const andt*>(&expr))
  {
    out << "(and ";
    for (auto &it : ptr->get_operands())
      generate_bool_expr(*it, out);
    out << ")";
  }
  else if (auto ptr = dynamic_cast<const ort*>(&expr))
  {
    out << "(or ";
    for (auto &it : ptr->get_operands())
      generate_bool_expr(*it, out);
    out << ")";
  }
  else if (auto ptr = dynamic_cast<const xort*>(&expr))
  {
    out << "(xor ";
    for (auto &it : ptr->get_operands())
      generate_bool_expr(*it, out);
    out << ")";
  }
  else
  {
    std::stringstream s;
    s << "Unexpected bool_exprt: " << expr << "\n";
    throw std::runtime_error(s.str());
  }
}


















