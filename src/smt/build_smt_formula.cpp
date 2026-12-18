#include <sstream>

#include "build_smt_formula.h"

#include <iostream>

void build_smt_formulat::build(const queryt &query, smt_formulat &result)
{
  std::cout << "Building SMT formula from query...\n";
  // copying all symbols declarations
  result.syms_declarations = query.get_symbols_declarations();
  // copying all flows definitions
  result.flow_definitions = query.get_flow_definitions();

  for (auto &it : query.get_ssa_path_formula().get_segments())
  {
    if (auto ptr = dynamic_cast<const assign_segmentt*>(it.get()))
    {
      build_assign_segment(*ptr, result);
    }
    else if (auto ptr = dynamic_cast<const guard_segmentt*>(it.get()))
    {
      build_guard_segment(*ptr, result);
    }
    else if (auto ptr = dynamic_cast<const invt_segmentt*>(it.get()))
    {
      build_invt_segment(*ptr, result);
    }
    else if (auto ptr = dynamic_cast<const odes_segmentt*>(it.get()))
    {
      build_odes_segment(*ptr, result);
    }
    else
    {
      std::stringstream s;
      s << "Segment of type \"" << it->get_type() 
        << "\" cannot be converted to SMT";
      throw std::runtime_error(s.str());
    }
  }
}

void build_smt_formulat::build_assign_segment(
    const assign_segmentt &segment,
    smt_formulat &result)
{
  for (auto &it : segment.get_assignments())
  {
    build_assign(*it, result);
  }
}

void build_smt_formulat::build_guard_segment(
    const guard_segmentt &segment,
    smt_formulat &result)
{
  result.constraints.push_back(segment.get_expr().clone());
}

void build_smt_formulat::build_invt_segment(
    const invt_segmentt &segment,
    smt_formulat &result)
{
  result.invariants.push_back(segment.clone());
}

void build_smt_formulat::build_odes_segment(
    const odes_segmentt &segment,
    smt_formulat &result)
{
  result.integrals.push_back(segment.clone());
}

void build_smt_formulat::build_assign(
    const assignt &assign,
    smt_formulat &result)
{
  if (auto ptr = dynamic_cast<real_exprt*>(&assign.get_rhs()))
  {
    auto constr = std::make_unique<equalt>(
        std::make_unique<symbol_exprt>(assign.get_symbol().clone()),
        ptr->clone());
    result.constraints.push_back(std::move(constr));
  }
  else if (auto ptr = dynamic_cast<intervalt*>(&assign.get_rhs()))
  {
    auto constr1 = std::make_unique<greater_equalt>(
        std::make_unique<symbol_exprt>(assign.get_symbol().clone()),
        ptr->get_left().clone());
    result.constraints.push_back(std::move(constr1));
    
    auto constr2 = std::make_unique<less_equalt>(
        std::make_unique<symbol_exprt>(assign.get_symbol().clone()),
        ptr->get_right().clone());
    result.constraints.push_back(std::move(constr2));
  }
  else
  {
    std::stringstream s;
    s << "The RHS of assignment \"" << assign 
      << "\" cannot be converted to SMT";
    throw std::runtime_error(s.str());
  }
}

