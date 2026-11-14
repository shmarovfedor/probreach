#include "path_formula.h"

void path_formulat::push(std::unique_ptr<path_segmentt> segment)
{
  segments.push_back(std::move(segment));
}
