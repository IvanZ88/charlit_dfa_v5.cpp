// charlit_dfa_v5.cpp
// ДКА-распознаватель символьных литералов C++ (упрощённый).
#include <cassert>
#include <string>

/// Просматривает диапазон массива символов [from, to).
/// Возвращает указатель на символ, следующий за последним принятым (т.е. за литералом).
/// Возвращает nullptr, если литерал не был успешно распознан.
const char* char_lit(const char *from, const char *to)
{
  // Не менее трёх символов.
  // Первый символ должен быть кавычкой, второй символ не должен быть кавычкой.
  if (to - from < 3 || from[0] != '\'' || from[1] == '\'')
    return nullptr;

  for (++from;;)
  {
    if (from == to)
      return nullptr;
    const char ch = *from++;
    if (ch == '\\' && from++ == to)
      return nullptr;
    if (ch == '\'')
      return from;
  }
}


inline std::size_t char_lit(const char *from, std::size_t len)
{
  const auto ptr = char_lit(from, from + len);
  return ptr ? ptr - from : 0;
}


int test_char_lit()
{
  using namespace std;
  const struct {
    string str; size_t len;
  } in1[] =
  {
    { "'a' ' '", 3 },
    { "'\\a'''", 4 },
    { "'1234'fff'", 6 },
    { "'\\''a'", 4 },
    { "'\"'\"'\"'", 3 }
  };

  int code = 0;
  for (auto &test : in1)
  {
    ++code;
    if (char_lit(test.str.data(), test.str.length()) != test.len)
      return code;
  }

  const string in2[] =
  {
    "'",
    "\"abc\"",
    "abracadabra",
    "''''",
    " 'a'",
    "'\\\'"
  };

  for (auto &test : in2)
  {
    ++code;
    if (char_lit(test.data(), test.length()) != 0)
      return code;
  }

  return 0;
}

int main()
{
  assert(test_char_lit() == 0);
  return 0;
}
