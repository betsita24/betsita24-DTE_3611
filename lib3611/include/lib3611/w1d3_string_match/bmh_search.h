#ifndef DTE3611_WEEK1_STRING_MATCH_BOYER_MORE_HORSPOOL_SEARCH_H
#define DTE3611_WEEK1_STRING_MATCH_BOYER_MORE_HORSPOOL_SEARCH_H

// stl
#include <iterator>
#include <ranges>

namespace dte3611::string_match::algorithms
{

  namespace detail
  {

    struct bmh_search_fn {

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
          using PatternValue_T = std::remove_cvref_t<decltype(std::invoke(s_proj, *s_first))>;

          const auto pattern_length = std::distance(s_first, s_last);
          const auto text_length = std::distance(first, last);

          if (pattern_length == 0) return first;
          if (pattern_length > text_length) return last;
          if (text_length == 0) return last;

          std::unordered_map<PatternValue_T, std::size_t> bad_char;
          std::size_t pat_len = static_cast<std::size_t>(pattern_length);

          for (std::size_t i = 0; i < pat_len - 1; ++i) {
              auto pattern_it = std::next(s_first, i);
              auto char_val = std::invoke(s_proj, *pattern_it);
              bad_char[char_val] = pat_len - i - 1;
          }

          auto text_it = first;
          while (std::distance(text_it, last) >= static_cast<decltype(pattern_length)>(pat_len)) {
              bool match = true;
              for (std::size_t j = 0; j < pat_len; ++j) {
                  auto text_char = std::next(text_it, j);
                  auto pattern_char = std::next(s_first, j);

                  if (!std::invoke(pred,
                                   std::invoke(proj, *text_char),
                                   std::invoke(s_proj, *pattern_char))) {
                      match = false;
                      break;
                  }
              }

              if (match) {
                  return text_it;
              }

              if (std::distance(text_it, last) > static_cast<decltype(pattern_length)>(pat_len)) {
                  auto lookahead_char = std::next(text_it, pat_len - 1);
                  auto current_char = std::invoke(proj, *lookahead_char);

                  std::size_t shift = pat_len;
                  if (auto found = bad_char.find(current_char); found != bad_char.end()) {
                      shift = found->second;
                  }

                  std::advance(text_it, shift);
              } else {
                  break;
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
  inline constexpr detail::bmh_search_fn bmh_search{};

}   // namespace dte3611::string_match::algorithms

#endif   // DTE3611_WEEK1_STRING_MATCH_BOYER_MORE_HORSPOOL_SEARCH_H
