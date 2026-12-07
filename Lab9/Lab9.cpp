#include <iostream>
#include <queue>
using namespace std;
#define MAXINT 32767      // 表示极大值，即 ∞
#define MAXVERNUM 20      // 最大顶点数量
typedef char VertexType;  // 顶点数据类型
typedef int ArcType;      // 边权值类型
bool visited[MAXVERNUM];  // 访问标记数组
// 邻接矩阵存储的无向网
struct AMUndirGraph
{
    VertexType vertexs[MAXVERNUM];        // 顶点表
    ArcType arcs[MAXVERNUM][MAXVERNUM];   // 邻接矩阵
    int vertexnum, arcnum;                // 实际顶点数和边数
};
// 定位顶点在图中的下标
int LocateVertex(const AMUndirGraph* graph, VertexType vertex)
{
    for (int i = 0; i < graph->vertexnum; i++)
        if (graph->vertexs[i] == vertex)
            return i;
    return -1;
}
// 采用邻接矩阵表示法创建无向网
AMUndirGraph* CreateUndirGraph()
{
    AMUndirGraph* graph = new AMUndirGraph;
    // 1. 提示输入顶点数和边数
    cout << "1. 请输入图的顶点数和边数（用空格隔开)：";
    cin >> graph->vertexnum >> graph->arcnum;
    // 2. 提示输入顶点信息
    cout << "2. 请输入 " << graph->vertexnum << " 个顶点的信息（用空格隔开)：";
    for (int i = 0; i < graph->vertexnum; i++)
        cin >> graph->vertexs[i];
    // 初始化邻接矩阵，全部置为 MAXINT
    for (int i = 0; i < graph->vertexnum; i++)
        for (int j = 0; j < graph->vertexnum; j++)
            graph->arcs[i][j] = MAXINT;
    // 3. 提示输入每条边的信息
    cout << "3. 请依次输入 " << graph->arcnum << " 条边的信息（格式：起点 终点 权值）：" << endl;
    for (int i = 0; i < graph->arcnum; i++)
    {
        VertexType v1, v2;
        ArcType weight;
        cout << "   请输入第 " << i + 1 << " 条边：";
        cin >> v1 >> v2 >> weight;
        int x = LocateVertex(graph, v1);
        int y = LocateVertex(graph, v2);
        // 无向图，对称赋值
        graph->arcs[x][y] = weight;
        graph->arcs[y][x] = weight;
    }
    return graph;
}
// 获取位置 pos 处的顶点信息
VertexType GetVertexInfo(const AMUndirGraph* graph, int pos)
{
    if (pos < 0 || pos >= graph->vertexnum)
        throw "Vertex position is not valid!";
    return graph->vertexs[pos];
}
// 返回顶点 vi 的第一个邻接点下标
int FirstAdjVertex(const AMUndirGraph* graph, int vi)
{
    if (vi < 0 || vi >= graph->vertexnum)
        throw "Vertex position is not valid!";
    for (int i = 0; i < graph->vertexnum; i++)
        if (graph->arcs[vi][i] != MAXINT)
            return i;
    return -1;
}
// 返回顶点 vi 相对于 vj 的下一个邻接点下标
int NextAdjVertex(const AMUndirGraph* graph, int vi, int vj)
{
    if (vi < 0 || vi >= graph->vertexnum || vj < 0 || vj >= graph->vertexnum)
        throw "Vertex position is not valid!";
    if (vi == vj)
        throw "Vertex vi cannot equal vertex vj!";

    for (int i = vj + 1; i < graph->vertexnum; i++)
        if (graph->arcs[vi][i] != MAXINT)
            return i;
    return -1;
}
// 打印邻接矩阵
void PrintMatrix(const AMUndirGraph* graph)
{
    cout << "\n邻接矩阵如下：" << endl;
    cout << "\t";
    for (int i = 0; i < graph->vertexnum; i++)
        cout << graph->vertexs[i] << "\t";
    cout << endl;
    for (int i = 0; i < graph->vertexnum; i++)
    {
        cout << graph->vertexs[i] << "\t";
        for (int j = 0; j < graph->vertexnum; j++)
        {
            if (graph->arcs[i][j] == MAXINT)
                cout << "∞" << "\t";
            else
                cout << graph->arcs[i][j] << "\t";
        }
        cout << endl;
    }
}
// 深度优先遍历（递归）
void DFS(const AMUndirGraph* graph, int vertex)
{
    cout << graph->vertexs[vertex] << " ";
    visited[vertex] = true;
    for (int v = FirstAdjVertex(graph, vertex);
        v >= 0;
        v = NextAdjVertex(graph, vertex, v))
    {
        if (!visited[v])
            DFS(graph, v);
    }
}
// 深度优先遍历图
void DFSTraverse(const AMUndirGraph* graph)
{
    for (int i = 0; i < graph->vertexnum; i++)
        visited[i] = false;
    for (int i = 0; i < graph->vertexnum; i++)
        if (!visited[i])
            DFS(graph, i);
}
// 广度优先遍历
void BFS(const AMUndirGraph* graph, int vertex)
{
    cout << graph->vertexs[vertex] << " ";
    visited[vertex] = true;
    queue<int> que;
    que.push(vertex);
    while (!que.empty())
    {
        int vi = que.front();
        que.pop();
        for (int vj = FirstAdjVertex(graph, vi);
            vj >= 0;
            vj = NextAdjVertex(graph, vi, vj))
        {
            if (!visited[vj])
            {
                cout << graph->vertexs[vj] << " ";
                visited[vj] = true;
                que.push(vj);
            }
        }
    }
}
// 广度优先遍历图
void BFSTraverse(const AMUndirGraph* graph)
{
    for (int i = 0; i < graph->vertexnum; i++)
        visited[i] = false;
    for (int i = 0; i < graph->vertexnum; i++)
        if (!visited[i])
            BFS(graph, i);
}
int main()
{
    // 调用带提示的创建函数
    AMUndirGraph* graph = CreateUndirGraph();
    // 打印矩阵
    PrintMatrix(graph);
    // DFS 遍历
    cout << "\nDFS遍历结果：";
    DFSTraverse(graph);
    cout << endl;
    // BFS 遍历
    cout << "BFS遍历结果：";
    BFSTraverse(graph);
    cout << endl;
    delete graph;
    system("pause"); // 防止窗口闪退
    return 0;
}