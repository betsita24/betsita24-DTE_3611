#ifndef DTE3611_WEEK1_STRING_MATCH_KARP_RABIN_SEARCH_H
#define DTE3611_WEEK1_STRING_MATCH_KARP_RABIN_SEARCH_H

// stl
#include <iterator>
#include <algorithm>

namespace dte3611::string_match::algorithms
{

  namespace detail
  {

    struct kr_search_fn {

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
          const auto pattern_length = std::distance(s_first, s_last);
          const auto text_length = std::distance(first, last);

          if (pattern_length == 0) return first;
          if (pattern_length > text_length) return last;
          if (text_length == 0) return last;

          const int base = 256;

          long long pattern_hash = 0;
          for (int i = 0; i < pattern_length; ++i) {
              auto char_val = static_cast<int>(std::invoke(s_proj, *std::next(s_first, i)));
              pattern_hash = pattern_hash * base + char_val;
          }

          long long text_hash = 0;
          for (int i = 0; i < pattern_length; ++i) {
              auto char_val = static_cast<int>(std::invoke(proj, *std::next(first, i)));
              text_hash = text_hash * base + char_val;
          }

          long long highest_power = 1;
          for (int i = 0; i < pattern_length - 1; ++i) {
              highest_power = (highest_power * base);
          }

          for (int i = 0; i <= text_length - pattern_length; ++i) {
              if (text_hash == pattern_hash) {
                  bool match = true;
                  for (int j = 0; j < pattern_length; ++j) {
                      auto text_char = std::next(first, i + j);
                      auto pattern_char = std::next(s_first, j);
                      if (!std::invoke(pred,
                                       std::invoke(proj, *text_char),
                                       std::invoke(s_proj, *pattern_char))) {
                          match = false;
                          break;
                      }
                  }
                  if (match) {
                      return std::next(first, i);
                  }
              }

              if (i < text_length - pattern_length) {
                  auto old_char = static_cast<int>(std::invoke(proj, *std::next(first, i)));
                  auto new_char = static_cast<int>(std::invoke(proj, *std::next(first, i + pattern_length)));

                  text_hash = (text_hash - old_char * highest_power) * base + new_char;
              }
          }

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
  inline constexpr detail::kr_search_fn kr_search{};


}   // namespace dte3611::string_match::algorithms

#endif   // DTE3611_WEEK1_STRING_MATCH_KARP_RABIN_SEARCH_H
