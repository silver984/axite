#include <axite/fnwrap.h>

namespace axite {

fnwrapbase::fnwrapbase() {
  fnwraphndlr::get()->push(this);
}

fnwraphndlr* fnwraphndlr::get() {
  static fnwraphndlr obj;
  return &obj;
}

void fnwraphndlr::push(fnwrapbase* ptr) {
  _avail.push_back(ptr);
}

void fnwraphndlr::resolveall() {
  for (fnwrapbase* obj : _avail)
    obj->_resolve();
  _avail.clear();
}

} // namespace axite