#include <gtest/gtest.h>
#include <iostream>

#ifdef _OPENMP
#include <omp.h>
#endif

#include "test_env.h"
#include "frontend.h"
#include "ast.h"
#include "symbol_table.h"
#include "build_symbol_table.h"
#include "complete_model.h"
#include "transition_graph.h"
#include "build_transition_graph.h"
#include "trace.h"
#include "build_traces.h"
#include "path_formula.h"
#include "build_path_formula.h"
#include "ssa_symbol.h"
#include "ssa_context.h"
#include "ssa_path_formula.h"
#include "build_ssa_path_formula.h"

using namespace std;

TEST(transition_graph_car_test, testing_transition_graph_car)
{
  // parsing the model
  frontendt frontend;
  
  std::string model_path = string(PROBREACH_TEST_MODELS_DIR) + "/" +
    "/cars/car_stopping_nonlinear_1.pdrh";

  //std::string model_path = string(PROBREACH_TEST_MODELS_DIR) + "/" +
  //  "good/good_4.pdrh";

  if (frontend.parse(model_path) != 0)
    return EXIT_FAILURE;

  modelt &model = frontend.get_model(); 
  symbol_tablet sym_table;
  build_symbol_tablet builder;
  builder.build(sym_table, &model);
  std::cout << "Symbol table:\n";
  std::cout << sym_table;
  complete_modelt completer;
  completer.run(sym_table, model);
  std::cout << "Completed Model:\n";
  std::cout << model << "\n";
  build_transition_grapht transition_graph_builder(sym_table);
  transition_grapht graph;
  transition_graph_builder.build(graph);
  std::cout << "Transition graph:\n";
  std::cout << graph;
  build_tracest trace_gen(model, graph, sym_table, 3);
  //build_tracest trace_gen(model, graph, sym_table, 0);
  std::cout << "Traces:\n";
  build_path_formulat formula_builder(sym_table);
  while (tracet* trace = trace_gen.next())
  {
    std::cout << *trace << "\n";
    std::cout << "----------\n";
    path_formulat path_formula;
    formula_builder.build(path_formula, *trace);
    std::cout << "Path formula:\n";
    std::cout << path_formula;
    std::cout << "==========\n";
    ssa_path_formulat ssa_path_formula;
    build_ssa_path_formulat ssa_formula_builder;
  }
  symbolt sym("x");
  std::cout << "Symbol: " << sym << "\n";
  ssa_symbolt ssa_sym(sym, nullptr, 3, ssa_flow_rolet::solution);
  std::cout << "SSA symbol: " << ssa_sym << "\n";
  ssa_contextt context;
}
