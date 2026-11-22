#include <stdexcept>

namespace aritmetica {

double somar(double a, double b)
{
  return a + b;
}

double subtrair(double a, double b)
{
  return a - b;
}

double multiplicar(double a, double b)
{
  return a * b;
}

double dividir(double a, double b)
{
  if (b == 0.0) {
    throw std::domain_error("Divisão por zero.");
  }
  return a / b;
}

}
