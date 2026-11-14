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
public:
  build_path_formulat()
  {
  }

  void build(
      path_formulat &path_formula, 
      tracet &trace, 
      symbol_tablet &sym_table);

private:

};

#endif // PROBREACH_BUILD_PATH_FORMULA_H
