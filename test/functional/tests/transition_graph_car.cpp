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
#include "query.h"
#include "build_query.h"
#include "smt_formula.h"
#include "build_smt_formula.h"
#include "smt_generator.h"

using namespace std;

TEST(transition_graph_car_test, testing_transition_graph_car)
{
  // parsing the model
  frontendt frontend;
  
  //std::string model_path = string(PROBREACH_TEST_MODELS_DIR) + "/" +
  //  "cars/car_stopping_nonlinear_1.pdrh";

  //std::string model_path = string(PROBREACH_TEST_MODELS_DIR) + "/" +
  //  "good/good_4.pdrh";

  std::string model_path = string(PROBREACH_TEST_MODELS_DIR) + "/" +
    "bb/bb.pdrh";
  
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
  //build_tracest trace_gen(model, graph, sym_table, 3);
  //build_tracest trace_gen(model, graph, sym_table, 0);
  build_tracest trace_gen(model, graph, sym_table, 3);
  std::cout << "Traces:\n";
  build_path_formulat formula_builder(sym_table);
  build_ssa_path_formulat ssa_formula_builder;
  build_queryt query_builder;
  build_smt_formulat smt_builder;
  smt_generatort smt_gen;
  while (tracet* trace = trace_gen.next())
  {
    std::cout << *trace << "\n";
    std::cout << "++++++++++\n";
    path_formulat path_formula;
    formula_builder.build(path_formula, *trace);
    std::cout << "Path formula:\n";
    std::cout << path_formula;
    std::cout << "++++++++++\n";
    ssa_path_formulat ssa_path_formula;
    ssa_formula_builder.build(path_formula, ssa_path_formula);
    std::cout << "SSA path formula:\n";
    std::cout << ssa_path_formula;
    std::cout << "++++++++++\n";
    queryt query;
    query_builder.build_goal_reachability(ssa_path_formula, query);
    std::cout << "Query:\n";
    std::cout << query;
    std::cout << "++++++++++\n";
    smt_formulat smt_formula;
    smt_builder.build(query, smt_formula);
    std::cout << "SMT formula:\n";
    std::cout << smt_formula;
    std::cout << "++++++++++\n";
    std::cout << "Generated SMT formula:";
    smt_gen.generate(smt_formula, std::cout);
    std::cout << "==========\n";
  }
}
