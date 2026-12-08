#include <cassert>

#include "path_formula.h"

/// This needs to have input validation (i.e. a certain order of segments
/// must be enforced)
void path_formulat::push(std::unique_ptr<path_segmentt> segment)
{
  segments.push_back(std::move(segment));
}

void path_formulat::push(std::unique_ptr<init_assign_segmentt> segment)
{
  assert(segments.empty());
  segments.push_back(std::move(segment));
}

void path_formulat::push(std::unique_ptr<init_guard_segmentt> segment)
{
  assert(dynamic_cast<init_assign_segmentt *>(segments.back().get()));
  segments.push_back(std::move(segment));
}

void path_formulat::push(std::unique_ptr<odes_segmentt> segment)
{
  assert(dynamic_cast<assign_segmentt *>(segments.back().get()) ||
      dynamic_cast<init_guard_segmentt *>(segments.back().get()));
  segments.push_back(std::move(segment));
}

void path_formulat::push(std::unique_ptr<jump_guard_segmentt> segment)
{
  assert(dynamic_cast<odes_segmentt *>(segments.back().get()) ||
      dynamic_cast<invt_segmentt *>(segments.back().get()));
  segments.push_back(std::move(segment));
}

void path_formulat::push(std::unique_ptr<goal_guard_segmentt> segment)
{
  assert(dynamic_cast<odes_segmentt *>(segments.back().get()) ||
      dynamic_cast<invt_segmentt *>(segments.back().get()));
  segments.push_back(std::move(segment));
}

void path_formulat::push(std::unique_ptr<reset_assign_segmentt> segment)
{
  assert(dynamic_cast<jump_guard_segmentt *>(segments.back().get()) ||
      dynamic_cast<invt_segmentt *>(segments.back().get()));
  segments.push_back(std::move(segment));
}

void path_formulat::push(std::unique_ptr<invt_segmentt> segment)
{
  assert(dynamic_cast<odes_segmentt *>(segments.back().get()) ||
      dynamic_cast<jump_guard_segmentt *>(segments.back().get()) ||
      dynamic_cast<goal_guard_segmentt *>(segments.back().get()));
  segments.push_back(std::move(segment));
}
