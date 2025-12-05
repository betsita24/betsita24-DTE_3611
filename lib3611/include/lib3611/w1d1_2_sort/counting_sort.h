#ifndef DTE3611_WEEK1_COUNTING_SORT_H
#define DTE3611_WEEK1_COUNTING_SORT_H

// stl
#include <iterator>
#include <algorithm>

namespace dte3611::sort::algorithms
{
  namespace detail
  {

    struct counting_sort_fn {

      /**************************
       *  Iterator Range Operator
       */

      // Type Generics
      template <std::random_access_iterator   Iterator_T,
                std::sentinel_for<Iterator_T> Sentinel_T,
                typename Compare_T    = std::ranges::less,
                typename Projection_T = std::identity>
      // Algorithm type requirements
      requires std::sortable<Iterator_T, Compare_T, Projection_T>
      // Return value
      constexpr Iterator_T
      // Call-operator signature
      operator()(Iterator_T first, Sentinel_T last,
                 Compare_T comp = {}, Projection_T proj = {}) const
      {
          auto size = std::distance(first, last);
          if (size <= 1) return first;

          auto min_max = std::minmax_element(first, last, comp);
          auto min_val = proj(*min_max.first);
          auto max_val = proj(*min_max.second);

          if (min_val == max_val) return std::next(first, size);

          auto range = max_val - min_val + 1;
          std::vector<size_t> count(range, 0);

          for (auto it = first; it != last; ++it) {
              auto value = proj(*it);
              count[value - min_val]++;
          }

          for (size_t i = 1; i < count.size(); ++i) {
              count[i] += count[i - 1];
          }

          using ValueType = typename std::iterator_traits<Iterator_T>::value_type;
          std::vector<ValueType> output(size);

          for (auto it = std::make_reverse_iterator(last);
               it != std::make_reverse_iterator(first); ++it) {
              auto value = proj(*it);
              size_t index = value - min_val;
              output[count[index] - 1] = *it;
              count[index]--;
          }

          std::copy(output.begin(), output.end(), first);

          return std::next(first, size);
          //        static_assert(false, "Complete the code");
      }

      /******************
       *  Ranges Operator
       */

      // Type Generics
      template <std::ranges::random_access_range Range_T,
                typename Compare_T    = std::ranges::less,
                typename Projection_T = std::identity>
      // Algorithm type requirements
      requires std::sortable<std::ranges::iterator_t<Range_T>, Compare_T,
                             Projection_T>
      // Return value
      constexpr std::ranges::borrowed_iterator_t<Range_T>
      // Call-operator signature
      operator()(Range_T&& range, Compare_T comp = {},
                 Projection_T proj = {}) const
      {
        return (*this)(std::ranges::begin(range), std::ranges::end(range),
                       std::move(comp), std::move(proj));
//        static_assert(false, "Complete the code"
//                             "- find the appropriate call signature in the "
//                             "cpp reference documentation.");
      }
    };

  }   // namespace detail

  // Niebloid API Instantiation
  inline constexpr detail::counting_sort_fn counting_sort{};


}   // namespace dte3611::sort::algorithms

#endif   // DTE3611_WEEK1_COUNTING_SORT_H
