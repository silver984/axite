#include "fn_wrap.h"

namespace axite {

fn_wrap_base::fn_wrap_base() {
  fn_wrap_handler::get()->push(this);
}

fn_wrap_handler* fn_wrap_handler::get() {
  static fn_wrap_handler obj;
  return &obj;
}

void fn_wrap_handler::push(fn_wrap_base* ptr) {
  _avail.push_back(ptr);
}

void fn_wrap_handler::resolve_all_and_clear() {
  for (fn_wrap_base* obj : _avail) obj->_resolve();
  _avail.clear();
}

} // namespace axite