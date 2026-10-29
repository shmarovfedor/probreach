//
// Created by fedor on 26/02/16.
//

#ifndef PROBREACH_DREAL_SOLVER_H
#define PROBREACH_DREAL_SOLVER_H

#include <string>

#include "box.h"
#include "solver.h"

class dreal_solvert : public solvert
{
public:

  dreal_solvert(std::string solver_bin_path) : solvert(solver_bin_path)
  {
  }

  solver_resultt solve(
      const std::string &file_path, 
      const std::string &args, 
      double timeout) const override;

  /// This is the old version of the implementation that uses
  /// "system(...)" to call the solver instead of "fork(...)".
  /// This method does not have a "timeout" option. But when this is not
  /// needed, this version might lead to less overheads caused by continuous
  /// polling of the child process when "fork(...)" is used.
  solver_resultt solve2(
      const std::string &file_path,
      const std::string &args) const;
};

#endif //PROBREACH_DREAL_SOLVER_H
