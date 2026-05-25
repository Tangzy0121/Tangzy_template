// PBDS 顺序统计 (Ordered Set / Map)
// Category: 杂类 (Utilities)

#include <ext/pb_ds/assoc_container.hpp>
template<typename K, typename V = __gnu_pbds::null_type, typename Comp = less<K>>
using ordered_map = __gnu_pbds::tree<K, V, Comp,
__gnu_pbds::rb_tree_tag, __gnu_pbds::tree_order_statistics_node_update>;
template<typename K, typename Comp = less<K>>
using ordered_set = ordered_map<K, __gnu_pbds::null_type, Comp>;
// ordered_set.find_by_order(idx)  -> 第 idx 小 (0-indexed)
// ordered_set.order_of_key(key)   -> 严格小于 key 的个数
