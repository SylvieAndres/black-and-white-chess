#include <stdio.h>
#include <stdlib.h>

int dirs[8][2] = {{-1,0},{1,0},{0,-1},{0,1},{-1,-1},{-1,1},{1,-1},{1,1}};

typedef struct TreeNode {
    int board[8][8];      // 棋盘状态
    int player;           // 轮到谁下
    int move[2];          // 上一步走法
    struct TreeNode *children[64];  // 子节点
    int childCount;       // 子节点数量
    int value;            // 节点价值
} TreeNode;

int i, j;
int d,x,y; 

// 检查合法走法
int canMove(int b[8][8], int r, int c, int p) {
    if (b[r][c] != -1) return 0;
    
    for (d = 0; d < 8; d++) {
        int dr = dirs[d][0], dc = dirs[d][1];
        int nr = r + dr, nc = c + dc;
        int found = 0;
        
        while (nr >= 0 && nr < 8 && nc >= 0 && nc < 8 && b[nr][nc] == 1-p) {
            nr += dr; nc += dc; found = 1;
        }
        
        if (found && nr >= 0 && nr < 8 && nc >= 0 && nc < 8 && b[nr][nc] == p) {
            return 1;
        }
    }
    return 0;
}

// 执行走法
void makeMove(int b[8][8], int r, int c, int p) {
    int op = 1-p;
    b[r][c] = p;
    
    for (d = 0; d < 8; d++) {
        int dr = dirs[d][0], dc = dirs[d][1];
        int nr = r + dr, nc = c + dc;
        
        int canFlip = 0;
        while (nr >= 0 && nr < 8 && nc >= 0 && nc < 8 && b[nr][nc] == op) {
            nr += dr; nc += dc; canFlip = 1;
        }
        
        if (canFlip && nr >= 0 && nr < 8 && nc >= 0 && nc < 8 && b[nr][nc] == p) {
            nr = r + dr; nc = c + dc;
            while (b[nr][nc] == op) {
                b[nr][nc] = p;
                nr += dr; nc += dc;
            }
        }
    }
}

// 计算黑棋数量
int countBlack(int b[8][8]) {
    int count = 0;
    for (i = 0; i < 8; i++)
        for (j = 0; j < 8; j++)
            if (b[i][j] == 1) count++;
    return count;
}

// 创建节点,二叉树 
TreeNode* createNode(int board[8][8], int player, int move[2]) {
    TreeNode* node = (TreeNode*)malloc(sizeof(TreeNode));
    for (i = 0; i < 8; i++)
        for (j = 0; j < 8; j++)
            node->board[i][j] = board[i][j];
    node->player = player;
    node->move[0] = move[0];
    node->move[1] = move[1];
    node->childCount = 0;
    for (i = 0; i < 64; i++) node->children[i] = NULL;
    return node;
}

// 展开节点（生成所有子节点）
void expandNode(TreeNode* node) {
    if (node->childCount > 0) return;
    
    int moves[64][2];
    int moveCount = 0;
    
    // 收集所有合法走法
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            if (node->board[i][j] == -1 && canMove(node->board, i, j, node->player)) {
                moves[moveCount][0] = i;
                moves[moveCount][1] = j;
                moveCount++;
            }
        }
    }
    
    // 如果无棋可下
    if (moveCount == 0) {
        // 检查对手是否有棋可下
        int oppCan = 0;
        for (i = 0; i < 8 && !oppCan; i++) {
            for (j = 0; j < 8; j++) {
                if (node->board[i][j] == -1 && canMove(node->board, i, j, 1-node->player)) {
                    oppCan = 1;
                    break;
                }
            }
        }
        
        if (oppCan) {
            // 创建跳过回合的节点
            int skipMove[2] = {-1, -1};  // 特殊标记，表示跳过
            TreeNode* skipNode = createNode(node->board, 1-node->player, skipMove);
            node->children[node->childCount++] = skipNode;
        }
        return; 
    }
    
    // 为每个走法创建子节点
    for (i = 0; i < moveCount; i++) {
        int newBoard[8][8];
        for (x = 0; x < 8; x++)
            for (y = 0; y < 8; y++)
                newBoard[x][y] = node->board[x][y];
        
        makeMove(newBoard, moves[i][0], moves[i][1], node->player);
        node->children[node->childCount++] = createNode(newBoard, 1-node->player, moves[i]);
    }
}

// 构建完整的博弈树
void buildTree(TreeNode* root, int depth) {
    if (depth <= 0) return;
    
    expandNode(root);
    
    for (i = 0; i < root->childCount; i++) {
        buildTree(root->children[i], depth - 1);
    }
}

// 计算节点价值（Minimax）
int computeValue(TreeNode* node) {
    // 如果是叶子节点
    if (node->childCount == 0) {
        return countBlack(node->board);
    }
    
    if (node->player == 1) {  // 黑棋，取最大值
        int maxVal = -1000;
        for (i = 0; i < node->childCount; i++) {
            int val = computeValue(node->children[i]);
            if (val > maxVal) maxVal = val;
        }
        return maxVal;
    } else {  // 白棋，取最小值
        int minVal = 1000;
        for (i = 0; i < node->childCount; i++) {
            int val = computeValue(node->children[i]);
            if (val < minVal) minVal = val;
        }
        return minVal;
    }
}

// 释放树内存
void freeTree(TreeNode* node) {
    if (node == NULL) return;
    
    for (i = 0; i < node->childCount; i++) {
        freeTree(node->children[i]);
    }
    free(node);
}

int main() {
    int initialBoard[8][8];
    
    // 读取棋盘
    for (i = 0; i < 8; i++)
        for (j = 0; j < 8; j++)
            scanf("%d", &initialBoard[i][j]);
    
    // 创建根节点
    int rootMove[2] = {-1, -1};  // 根节点没有上一步
    TreeNode* root = createNode(initialBoard, 1, rootMove);
    
    // 构建博弈树（深度=剩余空格数+1，但这里我们构建完整树直到终局）
    // 由于只剩4空格，最多深度5（包含根节点）
    buildTree(root, 5);
    
    // 计算最佳值
    int result = computeValue(root);
    printf("%d\n", result);
    
    // 释放内存
    freeTree(root);
    
    return 0;
}
