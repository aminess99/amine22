/* مولّد بأداة native/jsc من public/football: لا تعدّله هنا */
#pragma once
namespace g {
inline Arr<Str> ordersFor(Ref<OrdersFor> p) {
  return ORDERS.keys().filter([&](Str k) -> Bool { return Bool(tr(ORDERS[k][1].includes(p->ln)) && ((k != s_wide) || (fabs(p->base[1]) > .6))); });
}
}  // namespace g
