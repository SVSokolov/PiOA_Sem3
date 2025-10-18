#include <iostream>

/// <summary>
/// Класс для представления взвешенного неориентированного графа без кратных ребер и петель через матрицу смежности
/// </summary>
class Graph
{
public:
  /// <summary>
  /// Конструктор. Создает двумерный массив для хранения матрицы смежности графа
  /// </summary>
  /// <param name="n">Количество вершин графа</param>
  Graph(int n)
  {
    size = n;
    adj_matrix = new double* [size];
    for (int i = 0; i < size; i++)
    {
      adj_matrix[i] = new double[size];
      memset(adj_matrix[i], 0, size * sizeof(double));
    }
  }

  /// <summary>
  /// Деструктор. Освобождает память, выделенную под хранение матрицы смежности
  /// </summary>
  ~Graph()
  {
    for (int i = 0; i < size; i++)
    {
      delete[] adj_matrix[i];
    }

    delete[] adj_matrix;
  }

  /// <summary>
  /// Возвращает количество вершин графа
  /// </summary>
  /// <returns>Количество вершин графа</returns>
  int V() const { return size; }

  /// <summary>
  /// Возвращает количество ребер графа
  /// </summary>
  /// <returns>Количество ребер графа</returns>
  int E() const
  {
    int sum = 0;
    for (int i = 0; i < size; i++)
    {
      for (int j = i + 1; j < size; j++)
      {
        if (adj_matrix[i][j] > 0)
          sum++;
      }
    }

    return sum;
  }

  /// <summary>
  /// Добавление ребра в граф
  /// </summary>
  /// <param name="v1">Первая смежная вершина ребра</param>
  /// <param name="v2">Вторая смежная вершина ребра</param>
  /// <param name="w">Вес ребра</param>
  void add_edge(int v1, int v2, double w)
  {
    if (v1 == v2) return;

    adj_matrix[v1][v2] = w;
    adj_matrix[v2][v1] = w;
  }

  /// <summary>
  /// Удаление ребра из графа
  /// </summary>
  /// <param name="v1">Первая смежная вершина ребра</param>
  /// <param name="v2">Вторая смежная вершина ребра</param>
  void remove_edge(int v1, int v2)
  {
    adj_matrix[v1][v2] = 0;
    adj_matrix[v2][v1] = 0;
  }

  /// <summary>
  /// Вывод матрицы смежности в поток
  /// </summary>
  /// <param name="os">Поток для вывода</param>
  /// <param name="g">Граф</param>
  /// <returns>Поток для вывода</returns>
  friend std::ostream& operator<<(std::ostream& os, const Graph& g)
  {
    os << "Vertices: " << g.V() << ", Edges: " << g.E() << std::endl;
    for (int i = 0; i < g.size; i++)
    {
      for (int j = 0; j < g.size; j++)
      {
        os << g.adj_matrix[i][j] << " ";
      }

      os << std::endl;
    }

    return os;
  }

protected:
  //Двумерный массив для хранения матрицы смежности графа
  double** adj_matrix = nullptr;
  //Количество вершин в графе
  int size = 0;
};

int main()
{
  Graph g(5);
  g.add_edge(0, 1, 1);
  g.add_edge(1, 2, 2);

  std::cout << g << std::endl;

  g.add_edge(3, 2, 3);
  std::cout << g << std::endl;

  g.remove_edge(2, 3);
  std::cout << g << std::endl;
}
