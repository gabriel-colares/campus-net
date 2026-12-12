#include "grafos/componentes.hpp"

#include <cassert>
#include <vector>

#include "grafos/communities.hpp"

int main()
{
  constexpr int quantidade = 6;
  const std::vector<Friendship> amizades = {
    {3, 5, 2026, 3, 1},
    {1, 4, 2026, 2, 10},
    {0, 3, 2026, 2, 3},
    {0, 5, 2026, 3, 10},
    {3, 0, 2026, 3, 15},
  };

  Grafo grafo(quantidade);
  for (const Friendship &amizade : amizades)
  {
    grafo.adicionarArco(amizade.a, amizade.b);
    grafo.adicionarArco(amizade.b, amizade.a);
  }

  // Componentes {0, 3, 5}, {1, 4} e {2}. O aluno 2 está isolado.
  const std::vector<int> rotulos = componentesAmizades(grafo);
  assert((rotulos == std::vector<int>{0, 1, 2, 0, 1, 0}));

  CommunityTracker comunidades(quantidade, amizades);
  assert(comunidades.MatchesComponents(rotulos));
  assert(componentesAmizades(Grafo()).empty());

  // Uma cadeia grande deve caber na pilha própria sem depender de recursão.
  constexpr int tamanhoCadeia = 100000;
  Grafo cadeia(tamanhoCadeia);
  for (int aluno = 1; aluno < tamanhoCadeia; ++aluno)
  {
    cadeia.adicionarArco(aluno - 1, aluno);
    cadeia.adicionarArco(aluno, aluno - 1);
  }
  assert(componentesAmizades(cadeia) == std::vector<int>(tamanhoCadeia, 0));
}
