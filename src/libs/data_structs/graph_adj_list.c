#include "data_structs/graph_adj_list.h"

#include "lang/assert.h"
#include "lang/memory.h"
#include "logger/log.h"

/* List node (access stored with DATA) has edge information (cast to edge_data_t). */
#define WEIGHT(edge_node) ( ((edge_data_t *)DATA(edge_node))->weight )
#define VERTEX(edge_node) ( ((edge_data_t *)DATA(edge_node))->vertex_number )

struct graph_descriptor {
  graph_type_et type;
  size_t number_of_vertices;
  List_T* edge_list;
};

static equal_data_FN equal_vertex_;
static free_data_FN free_edge_;

static bool
equal_vertex_(Object_T edge1, Object_T edge2)
{
  return
    ((edge_data_t*)edge1)->vertex_number == ((edge_data_t*)edge2)->vertex_number;
}

/*
 * Allocate the graph and the adjacency list. Allocate edge lists and
 * initialize them.
 */
Graph_T
Graph_new(size_t number_of_vertices, graph_type_et type)
{
  Require(number_of_vertices > 0);

  Graph_T graph;
  NEW(graph);

  graph->number_of_vertices = number_of_vertices;
  graph->type = type;

  /*
   * `graph` is set before TRY and not changed inside it, so it keeps its
   * value after `longjmp` and needs no `volatile`.
   */

  /* List of edges to all adjacent vertices. */
  // *INDENT-OFF*
  TRY
    graph->edge_list = ALLOC(number_of_vertices * sizeof(List_T));

  CATCH(Memory_Failed)
    Log_error("Memory allocation failed. Can't init adjacency list.");
    FREE(graph);
    RETHROW;

  END_TRY;
  // *INDENT-ON*

  for (size_t i = 0; i < number_of_vertices; ++i) {
    graph->edge_list[i] = List_new(); /* nullptr in practice. */
  }

  return graph;
}

/*
 * Allocate and append an `edge_data_t` node to a list.
 */
static void
edge_append_(List_T* p_list, vertex vertex_number, int16_t weight)
{
  edge_data_t* p_edgedata = ALLOC(sizeof(edge_data_t));

  p_edgedata->weight = weight;
  p_edgedata->vertex_number = vertex_number;

  // *INDENT-OFF*
  TRY
    List_append(p_list, (Object_T) p_edgedata);

  CATCH(Memory_Failed)
    Log_error("Memory allocation failed. Can't append to adjacency list.");
    FREE(p_edgedata);
  END_TRY;
  // *INDENT-ON*
}

void
Graph_add_edge(Graph_T graph, vertex vertex1, vertex vertex2, int16_t weight)
{
  Require(vertex1 < graph->number_of_vertices);
  Require(vertex2 < graph->number_of_vertices);

  Require(weight > 0);
  Require(weight < UNUSED_WEIGHT);

  edge_append_(&graph->edge_list[vertex1], vertex2, weight);

  if (graph->type == GRAPH_UNDIRECTED) {
    edge_append_(&graph->edge_list[vertex2], vertex1, weight);
  }
}

/*
 * Find the edge to `vertex_number` in `*p_list`, then free its data and
 * the list node. The list frees only the node.
 */
static bool
edge_delete_(List_T* p_list, vertex vertex_number)
{
  edge_t* p_found;

  edge_data_t data;
  data.vertex_number = vertex_number;

  if (!List_find_key(*p_list, equal_vertex_, (Object_T)&data, &p_found)) {
    return false;
  }

  Object_T edgedata = DATA(p_found);
  List_delete_node(p_list, p_found);
  FREE(edgedata);

  return true;
}

bool
Graph_delete_edge(Graph_T graph, vertex vertex1, vertex vertex2)
{
  Require(vertex1 < graph->number_of_vertices);
  Require(vertex2 < graph->number_of_vertices);

  if (!edge_delete_(&graph->edge_list[vertex1], vertex2)) {
    return false;
  }

  if (graph->type == GRAPH_UNDIRECTED) {
    return edge_delete_(&graph->edge_list[vertex2], vertex1);
  }

  return true;
}

bool
Graph_is_adjacent(Graph_T graph, vertex vertex1, vertex vertex2)
{
  Require(vertex1 < graph->number_of_vertices);
  Require(vertex2 < graph->number_of_vertices);

  edge_t* p_ignored;
  edge_data_t data;

  data.vertex_number = vertex2;

  return List_find_key(graph->edge_list[vertex1], equal_vertex_,
                       (Object_T)&data, &p_ignored);
}

void
Graph_size(Graph_T graph, size_t* p_vertex_cnt_out, size_t* p_edge_cnt_out)
{
  *p_vertex_cnt_out = graph->number_of_vertices;

  size_t edges = 0;
  for (size_t i = 0; i < graph->number_of_vertices; ++i) {
    edges += List_length(graph->edge_list[i] );
  }

  if (graph->type == GRAPH_UNDIRECTED) {
    edges /= 2;
  }

  *p_edge_cnt_out = edges;
}

edge_t*
Graph_edge_iterator(Graph_T graph, vertex vertex_number,
                    const edge_t* p_last_return)
{
  Require(vertex_number < graph->number_of_vertices);

  return List_iterator(graph->edge_list[vertex_number], p_last_return);
}

void
Graph_destroy(Graph_T* p_graph, free_data_FN free_data_fn)
{
  for (size_t i = 0; i < (*p_graph)->number_of_vertices; ++i)
  { List_destroy(& (*p_graph)->edge_list[i], free_data_fn); }

  FREE((*p_graph)->edge_list);
  FREE(*p_graph);
}

/* FREE is a macro and has no address. Edges are allocated with ALLOC. */
static void
free_edge_(void* p_edge)
{
  FREE(p_edge);
}

void
Graph_free(Graph_T* p_graph)
{
  Graph_destroy(p_graph, free_edge_);
}
