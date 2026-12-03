#include "data_structs/graph_adj_list.h"

#include <greatest.h>

TEST free_empty(void)
{
  Graph_T graph = Graph_new(3, GRAPH_UNDIRECTED);

  size_t vertex_cnt;
  size_t edge_cnt;
  Graph_size(graph, &vertex_cnt, &edge_cnt);

  ASSERT_EQ(3, vertex_cnt);
  ASSERT_EQ(0, edge_cnt);

  Graph_free(&graph);
  ASSERT_EQ(nullptr, graph);

  PASS();
}

TEST undirected_edge(void)
{
  Graph_T graph = Graph_new(3, GRAPH_UNDIRECTED);
  Graph_add_edge(graph, 0, 1, 7);

  ASSERT(Graph_is_adjacent(graph, 0, 1));
  ASSERT(Graph_is_adjacent(graph, 1, 0));
  ASSERT_FALSE(Graph_is_adjacent(graph, 0, 2));

  size_t vertex_cnt;
  size_t edge_cnt;
  Graph_size(graph, &vertex_cnt, &edge_cnt);

  ASSERT_EQ(1, edge_cnt);

  Graph_free(&graph);
  PASS();
}

TEST iterate_edges(void)
{
  Graph_T graph = Graph_new(4, GRAPH_DIRECTED);
  Graph_add_edge(graph, 0, 1, 7);
  Graph_add_edge(graph, 0, 3, 5);

  ASSERT_FALSE(Graph_is_adjacent(graph, 1, 0));

  edge_t* p_edge = Graph_edge_iterator(graph, 0, nullptr);
  ASSERT_EQ(1, ((edge_data_t*)DATA(p_edge))->vertex_number);
  ASSERT_EQ(7, ((edge_data_t*)DATA(p_edge))->weight);

  p_edge = Graph_edge_iterator(graph, 0, p_edge);
  ASSERT_EQ(3, ((edge_data_t*)DATA(p_edge))->vertex_number);
  ASSERT_EQ(5, ((edge_data_t*)DATA(p_edge))->weight);

  ASSERT_EQ(nullptr, Graph_edge_iterator(graph, 0, p_edge));

  Graph_free(&graph);
  PASS();
}

TEST delete_edge(void)
{
  Graph_T graph = Graph_new(3, GRAPH_UNDIRECTED);
  Graph_add_edge(graph, 0, 1, 7);
  Graph_add_edge(graph, 1, 2, 3);

  ASSERT(Graph_delete_edge(graph, 0, 1));
  ASSERT_FALSE(Graph_is_adjacent(graph, 0, 1));
  ASSERT_FALSE(Graph_is_adjacent(graph, 1, 0));
  ASSERT(Graph_is_adjacent(graph, 1, 2));

  ASSERT_FALSE(Graph_delete_edge(graph, 0, 1));

  Graph_free(&graph);
  PASS();
}

GREATEST_MAIN_DEFS();
int main(int argc, char** argv)
{
  GREATEST_MAIN_BEGIN();
  RUN_TEST(free_empty);
  RUN_TEST(undirected_edge);
  RUN_TEST(iterate_edges);
  RUN_TEST(delete_edge);
  GREATEST_MAIN_END();
}
