#ifndef DTE3611_WEEK1_STRING_MATCH_KNUTH_MORRIS_PRATT_SEARCH_H
#define DTE3611_WEEK1_STRING_MATCH_KNUTH_MORRIS_PRATT_SEARCH_H

// stl
#include <iterator>
#include <algorithm>

namespace dte3611::string_match::algorithms
{
  namespace detail
  {

    struct kmp_search_fn {

      /**************************
       *  Iterator Range Operator
       */

      // Type Generics
      template <std::forward_iterator           Iterator_T,
                std::sentinel_for<Iterator_T>   Sentinel_T,
                std::forward_iterator           S_Iterator_T,
                std::sentinel_for<S_Iterator_T> S_Sentinel_T,
                typename BinaryPredicate_T = std::ranges::equal_to,
                typename Projection_T      = std::identity,
                typename S_Projection_T    = std::identity>

      // Algorithm type requirements
      requires std::indirectly_comparable<Iterator_T, S_Iterator_T,
                                          BinaryPredicate_T, Projection_T,
                                          S_Projection_T>

      // Return value
      constexpr Iterator_T

      // Call-operator signature
      operator()(Iterator_T first, Sentinel_T last,
                 S_Iterator_T s_first, S_Sentinel_T s_last,
                 BinaryPredicate_T pred = {}, Projection_T proj = {},
                 S_Projection_T s_proj = {}) const
      {
          const auto text_length = std::distance(first, last);
          const auto pattern_length = std::distance(s_first, s_last);

          if (pattern_length == 0) return first;
          if (text_length < pattern_length) return last;
          if (text_length == 0) return last;

          std::vector<int> lps(pattern_length, 0);
          int len = 0;

          lps[0] = 0;

          for (int i = 1; i < pattern_length; ) {
              auto pattern_i = std::next(s_first, i);
              auto pattern_len = std::next(s_first, len);

              if (std::invoke(pred,
                              std::invoke(s_proj, *pattern_i),
                              std::invoke(s_proj, *pattern_len))) {
                  len++;
                  lps[i] = len;
                  i++;
              } else {
                  if (len != 0) {
                      len = lps[len - 1];
                  } else {
                      lps[i] = 0;
                      i++;
                  }
              }
          }

          int i = 0;
          int j = 0;

          while (i < text_length) {
              auto text_char = std::next(first, i);
              auto pattern_char = std::next(s_first, j);

              if (std::invoke(pred,
                              std::invoke(proj, *text_char),
                              std::invoke(s_proj, *pattern_char))) {
                  i++;
                  j++;
              }

              if (j == pattern_length) {
                  return std::next(first, i - j);
              } else if (i < text_length &&
                         !std::invoke(pred,
                                      std::invoke(proj, *std::next(first, i)),
                                      std::invoke(s_proj, *std::next(s_first, j)))) {
                  if (j != 0) {
                      j = lps[j - 1];
                  } else {
                      i++;
                  }
              }
          }
        // If no match return last
        return last;
        //      static_assert( false, "Complete the code" );
      }

      /******************
       *  Ranges Operator
       */

      // Type Generics
      template <std::ranges::forward_range Range_T,
                std::ranges::forward_range S_Range_T,
                typename BinaryPredicate_T = std::ranges::equal_to,
                typename Projection_T      = std::identity,
                typename S_Projection_T    = std::identity>

      // Algorithm type requirements
      requires std::indirectly_comparable<
        std::ranges::iterator_t<Range_T>, std::ranges::iterator_t<S_Range_T>,
        BinaryPredicate_T, Projection_T, S_Projection_T>

      // Return value
      constexpr std::ranges::iterator_t<Range_T>

      // Call-operator signature
      operator()(Range_T&& range, S_Range_T&& s_range,
                 BinaryPredicate_T pred = {}, Projection_T proj = {},
                 S_Projection_T s_proj = {}) const
      {
        return (*this)(std::ranges::begin(range), std::ranges::end(range),
                       std::ranges::begin(s_range), std::ranges::end(s_range),
                       std::move(pred), std::move(proj), std::move(s_proj));
//        static_assert(false, "Complete the code"
//                             "- find the appropriate call signature in the "
//                             "cpp reference documentation.");
      }

    };

  }   // namespace detail

  // Niebloid API Instantiation
  inline constexpr detail::kmp_search_fn kmp_search{};

}   // namespace dte3611::string_match::algorithms

#endif   // DTE3611_WEEK1_STRING_MATCH_KNUTH_MORRIS_PRATT_SEARCH_H
