//
// Created by fedor on 04/11/2026.
//

#ifndef PROBREACH_BUILD_PATH_FORMULA_H
#define PROBREACH_BUILD_PATH_FORMULA_H

#include "symbol_table.h"
#include "ast.h"
#include "path_formula.h"
#include "trace.h"

class build_path_formulat
{
private:
  symbol_tablet sym_table;
  const static symbolt default_time_symbol;

public:
  build_path_formulat(symbol_tablet &sym_table) : sym_table(sym_table)
  {
  }

  void build(path_formulat &path_formula, tracet &trace);

private:
  std::unique_ptr<assignt> build_time_bounds(const modet *mode);
  void build_init_assign_segment(path_formulat &path_formula, tracet &trace);
  void build_init_guard_segment(path_formulat &path_formula, tracet &trace);
  void build_odes_segment(path_formulat &path_formula, const modet *mode);
  void build_invt_segment(path_formulat &path_formula, const modet *mode);
  void build_jump_guard_segment(
      path_formulat &path_formula, 
      const transitiont *transition);
  void build_reset_assign_segment(
      path_formulat &path_formula, 
      const transitiont *transition);
  void build_goal_guard_segment(path_formulat &path_formula, tracet &trace);
};

#endif // PROBREACH_BUILD_PATH_FORMULA_H
