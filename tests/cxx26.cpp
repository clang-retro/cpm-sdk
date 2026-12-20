// C++26 test: ranges, std::format, coroutines, std::expected, std::mdspan,
// std::flat_map, saturation arithmetic and C++26 language features. It
// prints "ALL PASSED" when every check passes. -DNO_FLOAT_FORMAT leaves
// out std::format of a floating-point value, whose code does not fit in
// the 64 KiB code segment of the small and compact memory models.
// -DNO_RANGE_FORMAT leaves out std::format of a range, which does not fit
// with the rest of the test in the compact model, where far data pointers
// make the code larger.
// -DNO_FORMAT leaves out all of std::format, for the tiny model, which has
// 64 KiB for code and data together.
//
//   clang++ -std=c++2c -Os cxx26.cpp -o cxx26.exe
#include <algorithm>
#include <coroutine>
#include <cstdio>
#include <expected>
#include <flat_map>
#ifndef NO_FORMAT
#include <format>
#endif
#include <mdspan>
#include <functional>
#include <numeric>
#include <ranges>
#include <span>
#include <string>
#include <utility>
#include <vector>

static int failures;

/// Compare a result with the expected value and print a message if they
/// are not equal.
template <class T, class U>
static void check(const char *what, const T &got, const U &want) {
  if (got == want)
    return;
  ++failures;
  std::printf("FAIL: %s\n", what);
}

/// A generator coroutine that yields values of type T to a range-for loop.
template <class T> class generator {
public:
  struct promise_type {
    T value{};
    /// Make the generator object that owns this coroutine.
    generator get_return_object() {
      return generator{handle::from_promise(*this)};
    }
    /// Start suspended: the first value comes on the first resume.
    std::suspend_always initial_suspend() noexcept { return {}; }
    /// Stay suspended at the end, so that the generator destroys the frame.
    std::suspend_always final_suspend() noexcept { return {}; }
    /// Keep the yielded value and give control back to the caller.
    std::suspend_always yield_value(T v) noexcept {
      value = v;
      return {};
    }
    /// Nothing to do at co_return.
    void return_void() noexcept {}
    /// Exceptions are off; stop the program.
    void unhandled_exception() noexcept { __builtin_trap(); }
  };
  using handle = std::coroutine_handle<promise_type>;

  /// The input iterator of a range-for loop over the generator.
  struct iterator {
    handle h;
    /// Resume the coroutine to get the next value.
    iterator &operator++() {
      h.resume();
      return *this;
    }
    /// The value that the coroutine yielded last.
    T operator*() const { return h.promise().value; }
    /// The loop ends when the coroutine is done.
    bool operator==(std::default_sentinel_t) const { return h.done(); }
  };

  /// Take ownership of the coroutine frame.
  explicit generator(handle h) : h_(h) {}
  generator(const generator &) = delete("a generator owns its frame");
  /// Destroy the coroutine frame.
  ~generator() {
    if (h_)
      h_.destroy();
  }
  /// Resume to the first value and return an iterator at it.
  iterator begin() {
    h_.resume();
    return {h_};
  }
  /// The end of the values.
  std::default_sentinel_t end() { return {}; }

private:
  handle h_;
};

/// Yield the Fibonacci numbers below limit.
static generator<long> fibonacci(long limit) {
  long a = 0, b = 1;
  while (a < limit) {
    co_yield a;
    long next = a + b;
    a = b;
    b = next;
  }
}

/// Parse a decimal digit, or return an error message.
static std::expected<int, const char *> digit(char c) {
  if (c < '0' || c > '9')
    return std::unexpected("not a digit");
  return c - '0';
}

/// Return the first element of a pack (C++26 pack indexing).
template <class... Ts> constexpr auto first(Ts... ts) { return ts...[0]; }

/// Test the range adaptors and algorithms.
static void test_ranges() {
  namespace v = std::views;
  auto squares = v::iota(1, 10) | v::filter([](int i) { return i % 2; }) |
                 v::transform([](int i) { return i * i; }) |
                 std::ranges::to<std::vector>();
  check("filter/transform", squares, std::vector{1, 9, 25, 49, 81});
  check("fold_left", std::ranges::fold_left(squares, 0, std::plus{}), 165);
  int sum = 0;
  for (auto [i, s] : v::enumerate(squares))
    sum += static_cast<int>(i) * s;
  check("enumerate", sum, 9 + 50 + 147 + 324);
  std::vector a{1, 2, 3}, b{10, 20, 30};
  int dot = 0;
  for (auto [x, y] : v::zip(a, b))
    dot += x * y;
  check("zip", dot, 140);
  check("concat", std::ranges::to<std::vector>(v::concat(a, b)),
        std::vector{1, 2, 3, 10, 20, 30});
  check("stride", std::ranges::to<std::vector>(v::iota(0, 10) | v::stride(4)),
        std::vector{0, 4, 8});
  check("contains", std::ranges::contains(b, 20), true);
  check("chunk_by", std::ranges::distance(a | v::chunk_by(std::less{})), 1);
}

#ifndef NO_FORMAT
/// Test std::format with numbers, strings, ranges and padding.
static void test_format() {
  check("format int", std::format("{:>5}|{:<4}|{:^5}", 42, 7, "ab"),
        std::string("   42|7   | ab  "));
  check("format hex", std::format("{:#06x} {:b} {:o}", 255, 5, 8),
        std::string("0x00ff 101 10"));
  check("format long", std::format("{}", 1234567890L),
        std::string("1234567890"));
#ifndef NO_RANGE_FORMAT
  check("format range", std::format("{}", std::vector{1, 2, 3}),
        std::string("[1, 2, 3]"));
#endif
  check("format bool/char", std::format("{} {} {:?}", true, 'x', "q"),
        std::string("true x \"q\""));
#ifndef NO_FLOAT_FORMAT
  check("format float", std::format("{:.3f}", 3.14159),
        std::string("3.142"));
#endif
  check("formatted_size", std::formatted_size("{:08}", -12), 8u);
}
#endif

/// Test a generator coroutine.
static void test_coroutines() {
  std::vector<long> got;
  for (long f : fibonacci(100))
    got.push_back(f);
  check("generator",
        got, std::vector<long>{0, 1, 1, 2, 3, 5, 8, 13, 21, 34, 55, 89});
}

/// Test C++23 and C++26 vocabulary types and language features.
static void test_cxx26() {
  check("expected value", digit('7').value_or(-1), 7);
  check("expected error", digit('x').has_value(), false);
  check("expected and_then",
        digit('4').and_then([](int d) -> std::expected<int, const char *> {
          return d * 2;
        }).value(),
        8);
  int cells[6] = {1, 2, 3, 4, 5, 6};
  std::mdspan m(cells, 2, 3);
  check("mdspan", m[1, 2], 6);
  std::flat_map<int, char> fm{{3, 'c'}, {1, 'a'}, {2, 'b'}};
  check("flat_map", fm.begin()->second, 'a');
  check("saturating_add", std::saturating_add<signed char>(100, 100), 127);
  check("saturating_sub", std::saturating_sub<unsigned char>(1, 2), 0);
  std::span<int> s(cells);
  check("span at", s.at(5), 6);
  check("pack index", first(9, 'a', 2.0), 9);
  auto [_, second] = std::pair{1, 2};
  auto [_, third] = std::pair{1, 3};
  check("placeholder _", second + third, 5);
  static_assert(std::to_underlying(std::byte{3}) == 3);
}

/// Run the tests and print the result.
int main() {
  test_ranges();
#ifndef NO_FORMAT
  test_format();
#endif
  test_coroutines();
  test_cxx26();
  if (failures)
    std::printf("%d FAILED\n", failures);
  else
    std::puts("ALL PASSED");
  return failures != 0;
}
