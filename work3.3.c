#include <stdio.h>
#include <stdlib.h>

int dirs[8][2] = {{-1,0},{1,0},{0,-1},{0,1},{-1,-1},{-1,1},{1,-1},{1,1}};

typedef struct TreeNode{
    int board[8][8];
    int player;
    int move[2];
    struct TreeNode *children[64];
    int childCount;
    int value;
} TreeNode;

// 检查能否下棋 - 使用局部变量
int canMove(int b[8][8], int r, int c, int p) {
    if (b[r][c] != -1) return 0;
    
    int d;  // 局部变量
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

// 执行下棋 - 使用局部变量
void makeMove(int b[8][8], int r, int c, int p) {
    int op = 1-p;
    b[r][c] = p;
    int d;  // 局部变量
    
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

// 计算黑棋数量 - 使用局部变量
int countBlack(int b[8][8]) {
    int count = 0;
    int i, j;  // 局部变量
    for (i = 0; i < 8; i++)
        for (j = 0; j < 8; j++)
            if (b[i][j] == 1) count++;
    return count;
}

// 计算剩余空格数 - 使用局部变量
int countEmpty(int b[8][8]) {
    int count = 0;
    int i, j;  // 局部变量
    for (i = 0; i < 8; i++)
        for (j = 0; j < 8; j++)
            if (b[i][j] == -1) count++;
    return count;
}

// 创建节点 - 使用局部变量
TreeNode* createNode(int board[8][8], int player, int move[2]) {
    TreeNode* node = (TreeNode*)malloc(sizeof(TreeNode));
    int i, j;  // 局部变量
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

// 检查当前玩家是否有合法移动 - 使用局部变量
int hasValidMove(int b[8][8], int p) {
    int i, j;  // 局部变量
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            if (b[i][j] == -1 && canMove(b, i, j, p)) {
                return 1;
            }
        }
    }
    return 0;
}

// 检查游戏是否结束 - 使用局部变量
int isGameOver(int b[8][8]) {
    if (countEmpty(b) == 0) return 1;
    return !hasValidMove(b, 0) && !hasValidMove(b, 1);
}

// 展开节点（修复：正确处理跳过回合和终局）
void expandNode(TreeNode* node) {
    if (node->childCount > 0) return;
    
    // 如果游戏已结束，不展开
    if (isGameOver(node->board)) {
        return;
    }
    
    int moves[64][2];
    int moveCount = 0;
    int i, j;  // 局部变量
    
    // 收集当前玩家的合法走法
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            if (node->board[i][j] == -1 && canMove(node->board, i, j, node->player)) {
                moves[moveCount][0] = i;
                moves[moveCount][1] = j;
                moveCount++;
            }
        }
    }
    
    // 如果当前玩家无棋可下
    if (moveCount == 0) {
        // 检查对手是否有棋可下
        if (hasValidMove(node->board, 1 - node->player)) {
            // 创建跳过回合的节点（轮到对手）
            int skipMove[2] = {-1, -1};
            TreeNode* skipNode = createNode(node->board, 1 - node->player, skipMove);
            node->children[node->childCount++] = skipNode;
        }
        return;
    }
    
    // 为每个走法创建子节点
    int x, y;  // 局部变量
    for (i = 0; i < moveCount; i++) {
        int newBoard[8][8];
        for (x = 0; x < 8; x++)
            for (y = 0; y < 8; y++)
                newBoard[x][y] = node->board[x][y];
        
        makeMove(newBoard, moves[i][0], moves[i][1], node->player);
        node->children[node->childCount++] = createNode(newBoard, 1 - node->player, moves[i]);
    }
}

// 递归构建树
void buildTree(TreeNode* node) {
    if (isGameOver(node->board)) {
        return;
    }
    
    expandNode(node);
    
    int i;  // 局部变量
    for (i = 0; i < node->childCount; i++) {
        buildTree(node->children[i]);
    }
}

// 计算节点价值（修复：正确处理MinMax和跳过回合）
int computeValue(TreeNode *node) { 
    // 如果是叶子节点（游戏结束或无子节点）
    if (node->childCount == 0) {
        return countBlack(node->board);
    }
    
    int i; 
    
    // 判断当前节点是Max节点还是Min节点
    // 黑棋(1)是Max玩家，白棋(0)是Min玩家
    if (node->player == 1) {  // 当前轮到黑棋，他要最大化
        int maxVal = -1000;
        for (i = 0; i < node->childCount; i++) {
            int val = computeValue(node->children[i]);
            if (val > maxVal) maxVal = val;
        }
        return maxVal;
    } else {  // 当前轮到白棋，他要最小化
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
    
    int i;  
    for (i = 0; i < node->childCount; i++) {
        freeTree(node->children[i]);
    }
    free(node);
}

int main() {
    int initialBoard[8][8];
    int emptyCount = 0;
    int i, j;  // 局部变量
    
    // 读取棋盘
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            if (scanf("%d", &initialBoard[i][j]) != 1) {
                printf("输入格式错误！\n");
                return 1;
            }
            if (initialBoard[i][j] == -1) emptyCount++;
        }
    }
    
    // 验证输入
    if (emptyCount != 4) {
        printf("警告：棋盘有%d个空格，但要求是4个空格\n", emptyCount);
    }

    // 创建根节点 
    int rootPlayer;
    if (hasValidMove(initialBoard, 1)) {
        rootPlayer = 1;  // 黑棋有合法移动，黑棋先
    } else if (hasValidMove(initialBoard, 0)) {
        rootPlayer = 0;  // 黑棋无，白棋有，白棋先
    } else {
        rootPlayer = 1;  // 双方都无，默认黑棋（游戏马上结束）
    }
    
    int rootMove[2] = {-1, -1};
    TreeNode* root = createNode(initialBoard, rootPlayer, rootMove);
    
    // 构建博弈树
    buildTree(root);
    
    // 计算最佳值
    int result = computeValue(root);
    printf("%d\n", result);
    
    // 释放内存
    freeTree(root);
    
    return 0;
}
