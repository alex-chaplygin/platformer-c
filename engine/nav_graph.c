#include "nav_graph.h"
#include <stdio.h>
#include <stdlib.h>

/**
 * @brief Создает навигационный граф
 *
 * @param v_config Массив вершин с координатами
 * @param vertexs_count Количество вершин в массиве вершин
 * @param c_config Массив соединений между вершинами
 * @param connections_count Количество соединений в массиве соединений
 * @return Навигационный граф
 */
nav_graph_t create_nav_graph(vertexs_config_t v_config[], int vertexs_count, connections_config_t c_config[], int connections_count)
{
  nav_graph_t g;
  g.vertexs_count = vertexs_count;

  for (int i = 0; i < vertexs_count; i++)
    {
      vertex_t v;
      v.x = v_config[i].x;
      v.y = v_config[i].y;
      v.connections_count = 0;
      g.vertexs[i] = v;
    }

  for (int i = 0; i < connections_count; i++)
    {
      if (g.vertexs[c_config[i].vertex1].connections_count >= MAX_CONNECTIONS || g.vertexs[c_config[i].vertex2].connections_count >= MAX_CONNECTIONS)
	continue;
      
      g.vertexs[c_config[i].vertex1].connections[g.vertexs[c_config[i].vertex1].connections_count] = c_config[i].vertex2;
      g.vertexs[c_config[i].vertex1].connections_count++;

      g.vertexs[c_config[i].vertex2].connections[g.vertexs[c_config[i].vertex2].connections_count] = c_config[i].vertex1;
      g.vertexs[c_config[i].vertex2].connections_count++;
    }

  return g;
}

/**
 * @brief Заносит индексы соединенных вершин в переданный массив, вовзращает количество соединений
 *
 * @param g Навигационный граф
 * @param vertex_index Индекс вершины у которой нужно получить соединения
 * @param mas Массив в который запишуться индексы соединений
 * @return Количество соединений у вершины
 */
int get_vertex_connections (nav_graph_t g, int vertex_index, int mas[])
{
  if (vertex_index >= g.vertexs_count)
    return -1;

  for (int i = 0; i < g.vertexs[vertex_index].connections_count; i++)
    mas[i] = g.vertexs[vertex_index].connections[i];

  return g.vertexs[vertex_index].connections_count;
}

/**
 * @brief Возвращает вершину по индексу
 *
 * @param g Указатель на навигационный граф
 * @param vertex_index Индекс вершины
 * @return Вершина
 */
vertex_t *get_vertex(nav_graph_t *g, int vertex_index)
{
  if (vertex_index >= g->vertexs_count)
    return NULL;

  return &g->vertexs[vertex_index];
}

/**
 * @brief Возвращает количество соединений у вершины
 *
 * @param g Навигационный граф
 * @param vertex_index Индекс вершины
 * @return Количество соединений
 */
int get_vertex_connections_count(nav_graph_t g, int vertex_index)
{
  if (vertex_index >= g.vertexs_count)
    return -1;

  return g.vertexs[vertex_index].connections_count;
}

/**
 * @brief Возвращает индекс соединенной вершины
 *
 * @param g Навигационный граф
 * @param vertex_index Индекс вершины
 * @param connection_index Индекс соединения
 * @return Индекс соединенной вершины
 */
int get_vertex_connection_index(nav_graph_t g, int vertex_index, int connection_index)
{
  if (vertex_index >= g.vertexs_count || connection_index >= g.vertexs[vertex_index].connections_count)
    return -1;

  return g.vertexs[vertex_index].connections[connection_index];
}

/**
 * @brief Возвращает количество вершин у навигационного графа
 *
 * @param g Навигационный граф
 * @return Количество вершин
 */
int get_vertexs_count(nav_graph_t g)
{
  return g.vertexs_count;
}
