#define MAX_CONNECTIONS 30
#define MAX_VERTEXS 30

// Структура вершины
typedef struct {
  // Координата x
  int x;

  // Координата y
  int y;

  // Индексы соединенных вершин
  int connections[MAX_CONNECTIONS];

  // Количество соединений
  int connections_count;
} vertex_t;

// Структура навигационного графа
typedef struct {
  // Массив вершин
  vertex_t vertexs[MAX_VERTEXS];

  // Количество вершин
  int vertexs_count;
} nav_graph_t;

// Структура вершины для создания навигационного графа
typedef struct {
  // Координата x
  int x;

  // Координата y
  int y;
} vertexs_config_t;

// Структура соединений для созданий навигационного графа
typedef struct {
  // Первая вершина для соединения
  int vertex1;

  // Вторая вершина для соединения
  int vertex2;
} connections_config_t;

/**
 * @brief Создает навигационный граф
 *
 * @return Навигационный граф
 */
nav_graph_t create_nav_graph(vertexs_config_t v_config[], int vertexs_count, connections_config_t c_config[], int connections_count);

/**
 * @brief Заносит индексы соединенных вершин в переданный массив, вовзращает количество соединений
 *
 * @param g Навигационный граф
 * @param vertex_index Индекс вершины у которой нужно получить соединения
 * @param mas Массив в который запишуться индексы соединений
 * @return Количество соединений у вершины
 */
int get_vertex_connections (nav_graph_t g, int vertex_index, int mas[]);

/**
 * @brief Возвращает вершину по индексу
 *
 * @param g Указатель на навигационный граф
 * @param vertex_index Индекс вершины
 * @return Вершина
 */
vertex_t *get_vertex(nav_graph_t *g, int vertex_index);

/**
 * @brief Возвращает количество соединений у вершины
 *
 * @param g Навигационный граф
 * @param vertex_index Индекс вершины
 * @return Количество соединений
 */
int get_vertex_connections_count(nav_graph_t g, int vertex_index);

/**
 * @brief Возвращает индекс соединенной вершины
 *
 * @param g Навигационный граф
 * @param vertex_index Индекс вершины
 * @param connection_index Индекс соединения
 * @return Индекс соединенной вершины
 */
int get_vertex_connection_index(nav_graph_t g, int vertex_index, int connection_index);

/**
 * @brief Возвращает количество вершин у навигационного графа
 *
 * @param g Навигационный граф
 * @return Количество вершин
 */
int get_vertexs_count(nav_graph_t g);
