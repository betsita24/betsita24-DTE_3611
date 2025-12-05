#ifndef DTE3611_WEEK2_KNAPSACK_H
#define DTE3611_WEEK2_KNAPSACK_H

// stl
#include <vector>

//#include <iterator>
#include <ranges>
#include <algorithm>
#include <functional>

namespace dte3611::np::algorithms
{

  namespace detail
  {

    struct knapsack_01_fn {

      /**************************
       *  Iterator Range Operator
       */

        template <typename T>
        using Row = std::vector<T>;

        template <typename T>
        using Table = std::vector<Row<T>>;

      // Type Generics
      template <std::input_iterator           Iterator_T,
                std::sentinel_for<Iterator_T> Sentinel_T,
                std::weakly_incrementable     Output_T,
                typename ValueProjection_T  = std::identity,
                typename WeightProjection_T = std::identity>
      // Return value
      int
      // Call-operator signature
      operator()(Iterator_T  begin , Sentinel_T end,
                 Output_T  result , int  capacity ,
                 ValueProjection_T  value_projection ,
                 WeightProjection_T  weight_projection ) const
      {


          auto const count=std::ranges::distance(begin,end);

          Table<int> M(count + 1, Row<int>(capacity + 1, 0));
          if (count == 0) {
              return M[0][0];
          }
          Iterator_T current_it=begin;
          for(int i=1;i<=count;i++){
              if (current_it == end) break;

              auto current_weight=std::invoke(weight_projection,*current_it);
              auto current_value=std::invoke(value_projection,*current_it);

              for(int weight=0; weight<=capacity; weight++){
                  if(current_weight>weight)
                  {
                      M[i][weight]=M[i-1][weight];
                  }
                  else{
                      M[i][weight]=std::max(M[i-1][weight],(current_value + M[i-1][weight-current_weight]));

                  }
              }
              current_it++;
          }


          std::vector<Iterator_T> iterators;
          for (auto it = begin; it != end; ++it) {
              iterators.push_back(it);
          }

          auto weight=capacity;

          for(auto i=count;i>0;i--){
              auto current_weight=std::invoke(weight_projection,*iterators[i-1]);

              if(M[i][weight]==M[i-1][weight])
                  *result = false;

              else{

                  weight=weight-current_weight;
                  *result =true;

              }
              ++result;
          }


          return M[count][capacity];
      }

      /******************
       *  Ranges Operator
       */

      // Type Generics
      template <std::ranges::input_range  Range_T,
                std::weakly_incrementable Output_T,
                typename ValueProjection_T  = std::identity,
                typename WeightProjection_T = std::identity>
      // Return value
      auto
      // Call-operator signature
      operator()(Range_T&& range, Output_T result, int capacity,
                 ValueProjection_T  value_projection,
                 WeightProjection_T weight_projection) const
      {
        return (*this)(std::ranges::begin(range), std::ranges::end(range),
                       std::move(result), capacity, std::ref(value_projection),
                       std::ref(weight_projection));
        //      static_assert( false, "Complete the code - find the appropriate call signature in the cpp reference documentation." );
      }

    };

  }   // namespace detail

  inline constexpr detail::knapsack_01_fn knapsack_01{};


}   // namespace dte3611::np::algorithms


#endif   // DTE3611_WEEK2_KNAPSACK_H
