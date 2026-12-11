//
// Created by fedor on 10/12/26.
//

#ifndef PROBREACH_SSA_CONTEXT_H
#define PROBREACH_SSA_CONTEXT_H

#include <map>

#include "ssa_symbol.h"

class ssa_contextt
{
private:
  size_t depth;
  std::map<const symbolt *, ssa_symbolt> current_versions;

public:
  size_t get_depth() const
  {
    return depth;
  }

  void increment_depth()
  {
    ++depth;
  }

  std::pair<ssa_symbolt, ssa_symbolt> fresh_ode_pair(
    const symbolt &symbol,
    const modet *mode) const
  {
    return {
            ssa_symbolt(symbol, mode, depth, ssa_flow_rolet::initial),
            ssa_symbolt(symbol, mode, depth, ssa_flow_rolet::solution)};
  }

  const ssa_symbolt &get_current_version(const symbolt &symbol) const
  {
    return current_versions.at(&symbol);
  }

  void set_current_version(const symbolt &symbol, ssa_symbolt value)
  {
    current_versions.erase(&symbol);
    current_versions.emplace(&symbol, std::move(value));
  }
};
#endif //PROBREACH_SSA_CONTEXT_H
