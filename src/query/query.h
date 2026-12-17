//
// Created by fedor on 17/12/26.
//

#ifndef PROBREACH_QUERY_H
#define PROBREACH_QUERY_H

#include <map>
#include <set>

#include "ssa_path_formula.h"
#include "ssa_symbol.h"

class queryt
{
  friend class build_queryt;

private:
  // ssa_symbols declarations (all of them are of type Real by default)
  std::set<ssa_symbolt> syms_declarations;
  // flow_definitions
  std::map<const symbolt, const flowt*> flow_definitions;
  // ssa_path_formula
  ssa_path_formulat ssa_path_formula;

public:

  const auto &get_symbols_declarations() const
  {
    return syms_declarations;
  }

  const auto &get_flow_definitions() const
  {
    return flow_definitions;
  }

  const auto &get_ssa_path_formula() const
  {
    return ssa_path_formula;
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
    out << "; path formula\n";
    out << ssa_path_formula;
  }
  
  friend std::ostream &operator<<(std::ostream &os, const queryt &e)
  {
    e.print(os);
    return os;
  }

};
#endif //PROBREACH_QUERY_H

