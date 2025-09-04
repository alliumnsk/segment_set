#include <iostream>
#include <set>
#include <vector>
#include <algorithm>
#include <cassert>

// Utility to print ranges
template<class T>
void print_ranges(const T& ranges) {
    std::cout << "{ ";
    for (const auto& r : ranges) {
        std::cout << "[" << r.first << ", " << r.second << ") ";
    }
    std::cout << "}\n";
}

// Utility to print query result
template<class T>
void print_query(const std::vector<std::pair<T, T>>& result) {
    std::cout << "{ ";
    for (const auto& r : result) {
        std::cout << "[" << r.first << ", " << r.second << ") ";
    }
    std::cout << "}\n";
}

template<class T> struct segment_set {
   std::set<std::pair<T,T>> ranges;

   void insert (T start, T end) {
       if (start >= end) return;

       auto it = ranges.lower_bound({start, start});
       if (it != ranges.begin()) {
           auto prev = std::prev(it);
           if (prev->second >= start) {
               it = prev;
           }
       }

       T merged_start = start, merged_end = end;
       while (it != ranges.end() && it->first <= merged_end) {
           merged_start = std::min(merged_start, it->first);
           merged_end = std::max(merged_end, it->second);
           it = ranges.erase(it);
       }

       ranges.insert({merged_start, merged_end});
   };

   std::vector<std::pair<T,T>> query_narrow (T start, T end) {
       std::vector<std::pair<T, T>> result;
       if (start >= end) return result;
       // TODO

       auto it = ranges.lower_bound({start, start});
       if (it != ranges.begin()) {
           auto prev = std::prev(it);
           if (prev->second > start) {
               result.push_back(*prev);
           }
       }

       while (it != ranges.end() && it->first < end) {
           result.push_back(*it);
           ++it;
       }

       return result;
   };

   std::vector<std::pair<T,T>> query (T start, T end) {
       std::vector<std::pair<T, T>> result;
       if (start >= end) return result;

       auto it = ranges.lower_bound({start, start});
       if (it != ranges.begin()) {
           auto prev = std::prev(it);
           if (prev->second > start) {
               result.push_back(*prev);
           }
       }

       while (it != ranges.end() && it->first < end) {
           result.push_back(*it);
           ++it;
       }

       return result;
   };


   void erase (T start, T end) {
       if (start >= end || ranges.empty()) return;

       auto it = ranges.lower_bound({start, start});
       if (it != ranges.begin()) {
           auto prev = std::prev(it);
           if (prev->second > start) {
               it = prev;
           }
       }

       std::vector<std::pair<T, T>> toAdd;
       std::vector<decltype(it)> toErase;

       while (it != ranges.end() && it->first < end) {
           if (it->second <= start) {
               ++it;
               continue;
           }

           if (it->first < start) {
               toAdd.emplace_back(it->first, start);
           }
           if (it->second > end) {
               toAdd.emplace_back(end, it->second);
           }
           toErase.push_back(it);
           ++it;
       }

       for (auto& e : toErase) {
           ranges.erase(e);
       }
       for (auto& p : toAdd) {
           ranges.insert(p);
       }
   };

}; // end class segment_set<T>

template<class T> struct segment_set_slow {
   std::vector<std::pair<T,T>> ranges;

   void insert (T start, T end) {
       if (start >= end) return;
       std::vector<std::pair<T,T>> result;

       size_t n=ranges.size();

       bool had_written=false;
       T u=start,v=end;

       for(size_t i=0;i<n;i++) {
          T a=ranges[i].first;
          T b=ranges[i].second;
          if(b<u) { // segment unaffected by insertion
              result.push_back(ranges[i]);
          } else if(a<=v) {
             u=std::min(a,u);
             v=std::max(b,v);
          } else {
              result.push_back(std::make_pair(u,v)); had_written=true;
              result.push_back(ranges[i]);
          }
       }
       if(!had_written) result.push_back(std::make_pair(u,v));

       ranges.swap(result);
   };

   std::vector<std::pair<T,T>> query (T start, T end) {
       std::vector<std::pair<T, T>> result;

       size_t n=ranges.size();

       for(size_t i=0;i<n;i++) {
          T u=std::max(ranges[i].first,start);
          T v=std::min(ranges[i].second,end);

          if(u<v) result.push_back(ranges[i]);
       }

       return result;
   };

   std::vector<std::pair<T,T>> query_narrow (T start, T end) {
       std::vector<std::pair<T, T>> result;

       size_t n=ranges.size();

       for(size_t i=0;i<n;i++) {
          T u=std::max(ranges[i].first,start);
          T v=std::min(ranges[i].second,end);

          if(u<v) result.push_back(std::make_pair(u,v));
       }

       return result;
   };

   void erase (T start, T end) {
       if (start >= end || ranges.empty()) return;
       std::vector<std::pair<T, T>> result;

       size_t n=ranges.size();

       for(size_t i=0;i<n;i++) {
          T a=ranges[i].first;
          T b=ranges[i].second;
          if(b<=start || a>=end) { // segment unaffected by removing
              result.push_back(ranges[i]);
          } else { // segment affected by removing might be or might be not split into two
            T u,v;
            u=ranges[i].first;
            v=std::min(ranges[i].second,start);

            if(u<v) result.push_back(std::make_pair(u,v));

            u=std::max(ranges[i].first,end);
            v=ranges[i].second;

            if(u<v) result.push_back(std::make_pair(u,v));

          }
       }

       ranges.swap(result);
   };

}; // end class segment_set_slow<T>

void test_complex_query() {
    std::cout << "\n=== Test: Query overlapping 3 segments ===\n";
    segment_set<int> ranges;

    // Insert non-overlapping ranges
    ranges.insert(10, 15);  // [10, 15)
    ranges.insert(20, 25);  // [20, 25)
    ranges.insert(30, 35);  // [30, 35)
    ranges.insert(40, 45);  // [40, 45)

    std::cout << "Current ranges: ";
    print_ranges(ranges.ranges);

    // Query [14, 32) -> overlaps [10,15), [20,25), [30,35)
    auto result = ranges.query(14, 32);

    std::cout << "Query [14,32): ";
    print_query(result);

    // Expected: [10,15), [20,25), [30,35)
    assert(result.size() == 3);
    assert(result[0] == std::make_pair(10, 15));
    assert(result[1] == std::make_pair(20, 25));
    assert(result[2] == std::make_pair(30, 35));

    std::cout << "? Query [14,32): 3 segments correctly returned.\n";

    // Another query: [24, 42) -> overlaps [20,25), [30,35), [40,45)
    result = ranges.query(24, 42);
    std::cout << "Query [24,42): ";
    print_query(result);

    assert(result.size() == 3);
    assert(result[0] == std::make_pair(20, 25));
    assert(result[1] == std::make_pair(30, 35));
    assert(result[2] == std::make_pair(40, 45));

    std::cout << "? Query [24,42): 3 segments correctly returned.\n";

    // Edge-heavy query: [15, 20) — should NOT include [10,15) or [20,25) if half-open
    result = ranges.query(15, 20);
    std::cout << "Query [15,20) (between gaps): ";
    print_query(result);
    assert(result.empty());
    std::cout << "? No overlap in gap [15,20).\n";

    // Broader query: [5, 50) — should get all 4
    result = ranges.query(5, 50);
    std::cout << "Query [5,50): ";
    print_query(result);
    assert(result.size() == 4);
    std::cout << "? Full span query returns all 4 segments.\n";
    /**/
}

void test_insert_merge_and_query() {
    std::cout << "\n=== Test: Insert that merges 3 segments ===\n";
    segment_set<int> ranges;

    ranges.insert(10, 15);
    ranges.insert(20, 25);
    ranges.insert(30, 35);
    ranges.insert(40, 45);

    std::cout << "Before merge insert: ";
    print_ranges(ranges.ranges);

    // Insert [14, 42) — overlaps all from [10,15) to [40,45)
    ranges.insert(14, 42);

    std::cout << "After insert [14,42): ";
    print_ranges(ranges.ranges);

    // Should be merged into one: [10,45)
    assert(ranges.ranges.size() == 1);
    assert(ranges.ranges.begin()->first == 10);
    assert(ranges.ranges.begin()->second == 45);

    auto result = ranges.query(5, 50);
    assert(result.size() == 1);
    assert(result[0] == std::make_pair(10, 45));
    std::cout << "? Merged into single range [10,45).\n";
}

void test_erase_complex() {
    std::cout << "\n=== Test: erase across 3 segments ===\n";
    segment_set<int> ranges;

    ranges.insert(0, 10);
    ranges.insert(20, 30);
    ranges.insert(40, 50);
    ranges.insert(60, 70);

    std::cout << "Before erase [8,65): ";
    print_ranges(ranges.ranges);

    // erase [8,65): affects [0,10), [20,30), [40,50), [60,70) ? partial cuts
    ranges.erase(8, 65);

    std::cout << "After erase [8,65): ";
    print_ranges(ranges.ranges);

    // Expected: [0,8), [65,70)
    assert(ranges.ranges.size() == 2);
    auto it = ranges.ranges.begin();
    assert(*it == std::make_pair(0, 8)); ++it;
    assert(*it == std::make_pair(65, 70));

    std::cout << "? erase across 3+ segments worked.\n";
}

void test_str() {
    std::cout << "\n=== Testing with T = std::string ===\n";
    segment_set<std::string> ranges;

    // Test 1: Insert non-overlapping
    ranges.insert(std::string{"apple"}, std::string{"banana"});   // [apple, banana)
    ranges.insert(std::string{"kiwi"}, std::string{"mango"});     // [kiwi, mango)
    assert(ranges.ranges.size() == 2);
    std::cout << "After two inserts: "; print_ranges(ranges.ranges);

    // Test 2: Insert overlapping -> merge
    ranges.insert(std::string{"banana"}, std::string{"kiwi"});    // Fill gap -> now [apple, mango)?
    assert(ranges.ranges.size() == 1);
    auto it = ranges.ranges.begin();
    assert(it->first == "apple");
    assert(it->second == "mango");
    std::cout << "After gap fill merge: "; print_ranges(ranges.ranges);

    // Test 3: Query overlapping
    auto res = ranges.query(std::string{"avocado"}, std::string{"cantaloupe"});
    assert(res.size() == 1);
    assert(res[0] == std::make_pair(std::string("apple"), std::string("mango")));
    std::cout << "Query [avocado, cantaloupe): "; print_ranges(res);

    // Test 4: Query non-overlapping
    res = ranges.query(std::string{"zebra"}, std::string{"zzz"});
    assert(res.empty());

    // Test 5: erase middle
    ranges.erase(std::string{"cherry"}, std::string{"grape"});  // cuts [apple, mango) -> [apple,cherry) [grape,mango)
    assert(ranges.ranges.size() == 2);
    it = ranges.ranges.begin();
    assert(it->first == "apple" && it->second == "cherry");
    ++it;
    assert(it->first == "grape" && it->second == "mango");

    std::cout << "After erase [cherry, grape): "; print_ranges(ranges.ranges);

    // Test 6: Insert that merges two parts
    ranges.insert(std::string{"cherry"}, std::string{"grape"});  // reconnects
    assert(ranges.ranges.size() == 1);
    assert(ranges.ranges.begin()->first == "apple");
    assert(ranges.ranges.begin()->second == "mango");

    // Test 7: Invalid range (start >= end)
    ranges.insert(std::string("z"), std::string{"a"});  // no effect
    assert(ranges.ranges.size() == 1); // still merged

    std::cout << "All string range tests passed! !\n";
}

using std::string;
using std::cin;
using std::cout;
using std::cerr;
using std::endl;

template<class T> int TestSS() {
	int n;
	cin >> n;
	int v=0;
	segment_set<T> set1;
	segment_set_slow<T> set2;

	while(n-->0) {
		int q;T u,v;
		cin >> q >> u >> v;
		switch(q) {
		case 1: 
			set1.insert(u,v);
			set2.insert(u,v);
			break;
		case 2: 
			set1.erase(u,v);
			set2.erase(u,v);
			break;
		case 3: {
			auto r1=set1.query(u,v);
			auto r2=set2.query(u,v);
			for(auto &e : r1) cout << e.first << " " << e.second << " " ; cout << endl;
			if(r1!=r2) {
				v=1;
				/*cout << "test fails!( ";*/
			}
			for(auto &e : r2) cout << e.first << " " << e.second << " " ; cout << ")"<< endl;
			}
			break;
	
		default: return 1;
		}
	}

	return v;
}

int main() {
	string type="int";
	cin >> type ;
	assert(type=="int" || type=="string");

	int v=0;
	if(type=="int") {
		v=TestSS<int>();
	} else
	if(type=="string") {
	    v=TestSS<string>();
	} else {
	  cerr << "unsupported type " << type << "\n";
	  v=1;
	}
	if(v) cerr << "There are errors!\n";
	else cout << "No errors.\n";


    return v;
}
