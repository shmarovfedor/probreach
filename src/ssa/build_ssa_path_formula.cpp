#include "build_ssa_path_formula.h"

void build_ssa_path_formulat::build(
  const path_formulat &path,
  ssa_path_formulat &result)
{
  context = ssa_contextt();

  for(const auto &segment : path.get_segments())
    build_segment(*segment, result);

  return result;
}

void build_ssa_path_formulat::build_segment(
  const path_segmentt &segment,
  ssa_path_formulat &result)
{
  if(auto init = dynamic_cast<const init_assign_segmentt *>(&segment))
  {
    build_init_assign_segment(*init, result);
    return;
  }

  if(auto reset = dynamic_cast<const reset_assign_segmentt *>(&segment))
  {
    build_reset_assign_segment(*reset, result);
    return;
  }

  if(auto init_guard = dynamic_cast<const init_guard_segmentt *>(&segment))
  {
    build_init_guard_segment(*init_guard, result);
    return;
  }
  
  if(auto jump_guard = dynamic_cast<const jump_guard_segmentt *>(&segment))
  {
    build_jump_guard_segment(*jump_guard, result);
    return;
  }
  
  if(auto goal_guard = dynamic_cast<const goal_guard_segmentt *>(&segment))
  {
    build_goal_guard_segment(*goal_guard, result);
    return;
  }

  if(auto invt = dynamic_cast<const invt_segmentt *>(&segment))
  {
    build_invt_segment(*invt, result);
    return;
  }

  if(auto odes = dynamic_cast<const odes_segmentt *>(&segment))
  {
    build_odes_segment(*odes, result);
    return;
  }

  throw std::runtime_error("Unsupported path segment");
}

std::unique_ptr<real_exprt> build_ssa_path_formulat::build_real_expr(
  const real_exprt &expr) const
{
  if(auto e = dynamic_cast<const symbol_exprt *>(&expr))
  {
    const symbolt &original = e->get_symbol();
    const ssa_symbolt &ssa = context.get_current_version(original);

    return std::make_unique<symbol_exprt>(ssa);
  }

  if(auto e = dynamic_cast<const numbert *>(&expr))
  {
    return e->clone();
  }
  
  if(auto e = dynamic_cast<const plust *>(&expr))
  {
    return std::make_unique<plust>(build_real_expr(e->get_value()));
  }
  
  if(auto e = dynamic_cast<const minust *>(&expr))
  {
    return std::make_unique<minust>(build_real_expr(e->get_value()));
  }
  
  if(auto e = dynamic_cast<const addt *>(&expr))
  {
    return std::make_unique<addt>(
        build_real_expr(e->get_left()),
        build_real_expr(e->get_right()));
  }
  
  if(auto e = dynamic_cast<const subt *>(&expr))
  {
    return std::make_unique<subt>(
        build_real_expr(e->get_left()),
        build_real_expr(e->get_right()));
  }

  if(auto e = dynamic_cast<const mult *>(&expr))
  {
    return std::make_unique<mult>(
        build_real_expr(e->get_left()),
        build_real_expr(e->get_right()));
  }

  if(auto e = dynamic_cast<const divt *>(&expr))
  {
    return std::make_unique<divt>(
        build_real_expr(e->get_left()),
        build_real_expr(e->get_right()));
  }

  if(auto e = dynamic_cast<const powt *>(&expr))
  {
    return std::make_unique<powt>(
        build_real_expr(e->get_left()),
        build_real_expr(e->get_right()));
  }
  
  if(auto e = dynamic_cast<const abst *>(&expr))
  {
    return std::make_unique<abst>(build_real_expr(e->get_value()));
  }
  
  if(auto e = dynamic_cast<const sqrtt *>(&expr))
  {
    return std::make_unique<sqrtt>(build_real_expr(e->get_value()));
  }
  
  if(auto e = dynamic_cast<const sint *>(&expr))
  {
    return std::make_unique<sint>(build_real_expr(e->get_value()));
  }
  
  if(auto e = dynamic_cast<const cost *>(&expr))
  {
    return std::make_unique<cost>(build_real_expr(e->get_value()));
  }
  
  if(auto e = dynamic_cast<const tant *>(&expr))
  {
    return std::make_unique<tant>(build_real_expr(e->get_value()));
  }
  
  if(auto e = dynamic_cast<const asint *>(&expr))
  {
    return std::make_unique<asint>(build_real_expr(e->get_value()));
  }
  
  if(auto e = dynamic_cast<const acost *>(&expr))
  {
    return std::make_unique<acost>(build_real_expr(e->get_value()));
  }
  
  if(auto e = dynamic_cast<const atant *>(&expr))
  {
    return std::make_unique<atant>(build_real_expr(e->get_value()));
  }
  
  if(auto e = dynamic_cast<const expt *>(&expr))
  {
    return std::make_unique<expt>(build_real_expr(e->get_value()));
  }
  
  if(auto e = dynamic_cast<const logt *>(&expr))
  {
    return std::make_unique<logt>(build_real_expr(e->get_value()));
  }
}

std::unique_ptr<bool_exprt> build_ssa_path_formulat::build_bool_expr(
  const bool_exprt &expr) const
{
  if(auto e = dynamic_cast<const truet *>(&expr))
  {
    return std::make_unique<truet>();
  }

  if(auto e = dynamic_cast<const falset *>(&expr))
  {
    return std::make_unique<falset>();
  }

  if(auto e = dynamic_cast<const greater_thant *>(&expr))
  {
    return std::make_unique<greater_thant>(
        build_real_expr(e->get_left()),
        build_real_expr(e->get_right()));
  }

  if(auto e = dynamic_cast<const less_thant *>(&expr))
  {
    return std::make_unique<less_thant>(
        build_real_expr(e->get_left()),
        build_real_expr(e->get_right()));
  }

  if(auto e = dynamic_cast<const greater_equalt *>(&expr))
  {
    return std::make_unique<greater_equalt>(
        build_real_expr(e->get_left()),
        build_real_expr(e->get_right()));
  }

  if(auto e = dynamic_cast<const less_equalt *>(&expr))
  {
    return std::make_unique<less_equalt>(
        build_real_expr(e->get_left()),
        build_real_expr(e->get_right()));
  }

  if(auto e = dynamic_cast<const equalt *>(&expr))
  {
    return std::make_unique<equalt>(
        build_real_expr(e->get_left()),
        build_real_expr(e->get_right()));
  }

  if(auto e = dynamic_cast<const not_equalt *>(&expr))
  {
    return std::make_unique<not_equalt>(
        build_real_expr(e->get_left()),
        build_real_expr(e->get_right()));
  }

  if(auto e = dynamic_cast<const nott *>(&expr))
  {
    return std::make_unique<nott>(build_bool_expr(e->get_value()));
  }

  if(auto e = dynamic_cast<const implyt *>(&expr))
  {
    return std::make_unique<implyt>(
        build_bool_expr(e->get_left()),
        build_bool_expr(e->get_right()));
  }

  if(auto e = dynamic_cast<const andt *>(&expr))
  {
    std::vector<std::unique_ptr<bool_exprt>> new_ops;
    for (auto &op : e->get_operands())
      new_ops.push_back(build_bool_expr(*op));

    return std::make_unique<andt>(std::move(new_ops));
  }
  
  if(auto e = dynamic_cast<const ort *>(&expr))
  {
    std::vector<std::unique_ptr<bool_exprt>> new_ops;
    for (auto &op : e->get_operands())
      new_ops.push_back(build_bool_expr(*op));

    return std::make_unique<ort>(std::move(new_ops));
  }
  
  if(auto e = dynamic_cast<const xort *>(&expr))
  {
    std::vector<std::unique_ptr<bool_exprt>> new_ops;
    for (auto &op : e->get_operands())
      new_ops.push_back(build_bool_expr(*op));

    return std::make_unique<xort>(std::move(new_ops));
  }
}













