//
// Created by fedor on 18/12/26.
//

#ifndef PROBREACH_SMT_FORMULA_H
#define PROBREACH_SMT_FORMULA_H

#include <map>
#include <set>

#include "ssa_path_formula.h"
#include "ssa_symbol.h"

class smt_formulat
{
  friend class build_smt_formulat;

private:
  // ssa_symbols declarations (all of them are of type Real by default)
  std::set<ssa_symbolt> syms_declarations;
  // flow_definitions
  std::map<const symbolt, const flowt*> flow_definitions;
  // constraints
  std::vector<std::unique_ptr<bool_exprt>> constraints;
  // invariants
  std::vector<std::unique_ptr<path_segmentt>> invariants;
  // integrals
  std::vector<std::unique_ptr<path_segmentt>> integrals;

public:
  
  const std::set<ssa_symbolt> &get_symbols_declarations() const
  {
    return syms_declarations;
  }

  const std::map<const symbolt, const flowt*> &get_flow_definitions() const
  {
    return flow_definitions;
  }

  const std::vector<std::unique_ptr<bool_exprt>> &get_constraints() const
  {
    return constraints;
  }

  const std::vector<std::unique_ptr<path_segmentt>> &get_invariants() const
  {
    return invariants;
  }
  
  const std::vector<std::unique_ptr<path_segmentt>> &get_integrals() const
  {
    return integrals;
  }
  
  void print(std::ostream &out) const
  {
    out << "; symbols declaration\n";
    for (auto &it : syms_declarations)
    {
      out << it << " : Real\n";
    }
    out << "; ode definitions\n";
    for (auto &it : flow_definitions)
    {
      out << it.first << " : " << *it.second << "\n";
    }
    out << "; integrals\n";
    for (auto &it : integrals)
    {
      out << *it << "\n";
    }
    out << "; invariants\n";
    for (auto &it : invariants)
    {
      out << *it << "\n";
    }
    out << "; constraints\n";
    for (auto &it : constraints)
    {
      out << *it << "\n";
    }
  }
  
  friend std::ostream &operator<<(std::ostream &os, const smt_formulat &e)
  {
    e.print(os);
    return os;
  }

};
#endif //PROBREACH_SMT_FORMULA_H
