//
// Created by fedor on 10/12/26.
//

#ifndef PROBREACH_SSA_PATH_FORMULA_H
#define PROBREACH_SSA_PATH_FORMULA_H

#include "path_formula.h"

class ssa_path_formulat
{
  friend class build_ssa_path_formulat;
  friend class build_queryt;

private:
  path_formulat path;

  void push(std::unique_ptr<path_segmentt> segment)
  {
    path.push(std::move(segment));
  }

public:
  const path_formulat &get_path() const
  {
    return path;
  }

  const auto &get_segments() const
  {
    return path.get_segments();
  }

  void print(std::ostream &out) const
  {
    path.print(out);
  }
  
  friend std::ostream &operator<<(std::ostream &os, const ssa_path_formulat &e)
  {
    e.print(os);
    return os;
  }

};
#endif //PROBREACH_SSA_PATH_FORMULA_H

