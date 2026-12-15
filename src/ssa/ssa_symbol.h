//
// Created by fedor on 10/12/26.
//

#ifndef PROBREACH_SSA_SYMBOLT_H
#define PROBREACH_SSA_SYMBOLT_H

#include "symbol.h"
#include "ast.h"

enum class ssa_flow_rolet
{
  initial,
  solution
};

class ssa_symbolt : public symbolt
{
private:
  const modet* mode;
  size_t depth;
  ssa_flow_rolet role;
  
public:
  ssa_symbolt(
    const symbolt &symbol, 
    const modet *mode, 
    size_t depth, 
    ssa_flow_rolet role)
    : symbolt(symbol),
          mode(mode),
          depth(depth),
          role(role)
  {
  }

  const size_t get_depth() const
  {
    return depth;
  }

  std::unique_ptr<symbolt> clone() const override
  {
    return std::make_unique<ssa_symbolt>(*this);
  }

  void print(std::ostream &out) const override
  {
    symbolt::print(out);
    if (mode)
      out << "@" << mode->get_symbol();

    out << "!" << depth;

    switch (role)
    {
      case ssa_flow_rolet::initial:
        out << "#0";
        break;
      case ssa_flow_rolet::solution:
        out << "#t";
        break;
      default:
        throw std::runtime_error("unknown ssa_flow_rolet option");
    }
  }
};
#endif //PROBREACH_SSA_SYMBOLT_H
