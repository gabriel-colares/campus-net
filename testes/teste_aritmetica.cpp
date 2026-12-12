#include <cassert>
#include <stdexcept>

#include "aritmetica.hpp"

int main()
{
  assert(aritmetica::somar(2.0, 3.0) == 5.0);
  assert(aritmetica::somar(-2.0, 0.0) == -2.0);
  assert(aritmetica::subtrair(2.0, 5.0) == -3.0);
  assert(aritmetica::multiplicar(-3.0, 2.0) == -6.0);
  assert(aritmetica::multiplicar(3.0, 0.0) == 0.0);
  assert(aritmetica::dividir(7.0, 2.0) == 3.5);
  assert(aritmetica::dividir(0.0, 2.0) == 0.0);

  bool rejeitou_zero = false;
  try {
    aritmetica::dividir(1.0, 0.0);
  } catch (const std::domain_error&) {
    rejeitou_zero = true;
  }
  assert(rejeitou_zero);
}
