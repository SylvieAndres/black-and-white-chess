#include <stdio.h>
#include <stdlib.h>


int dirs[8][2] = {{-1,0},{1,0},{0,-1},{0,1},{-1,-1},{-1,1},{1,-1},{1,1}};//方向数组 

typedef struct TreeNode{
    int board[8][8];
    int player;
    int move[2];
    struct TreeNode *children[64];//子节点指针数组 
    int childCount;
    int value;
	
}TreeNode;

// 检查能否下棋 
int canMove(int b[8][8], int r, int c, int p) {
    if (b[r][c] != -1) return 0;//如果是空格那不能下 
    
    int d;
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

// 执行下棋 
void makeMove(int b[8][8], int r, int c, int p) {
    int op = 1-p;
    b[r][c] = p;
    int d;
    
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
	int i,j;
    int count = 0;
    for (i = 0; i < 8; i++)
        for (j = 0; j < 8; j++)
            if (b[i][j] == 1) count++;
    return count;
}

// 计算剩余空格数
int countEmpty(int b[8][8]) {
	int i,j;
    int count = 0;
    for (i = 0; i < 8; i++)
        for (j = 0; j < 8; j++)
            if (b[i][j] == -1) count++;
    return count;
}

// 创建节点
struct TreeNode* createNode(int board[8][8], int player, int move[2]) {
    struct TreeNode* node = (TreeNode*)malloc(sizeof(TreeNode));
    int i,j;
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

// 检查游戏是否结束
int isGameOver(int b[8][8]) {
    // 没有空格了
    if (countEmpty(b) == 0)
	return 1;
    
    // 双方都不能下了 
    int blackCan = 0, whiteCan = 0;
    int i,j;
    for (i = 0; i < 8 && (!blackCan || !whiteCan); i++) { //黑棋为false或白棋为false 
        for (j = 0; j < 8; j++) {
            if (b[i][j] == -1) {
                if (!blackCan && canMove(b, i, j, 1)) blackCan = 1;
                if (!whiteCan && canMove(b, i, j, 0)) whiteCan = 1;
            }
        }
    }
    return !(blackCan || whiteCan);
}

// 展开节点（只展开到游戏结束）
void expandNode(struct TreeNode* node) {
    if (node->childCount > 0) return;
    
    // 如果游戏已结束，不展开
    if (isGameOver(node->board)) {
        return;
    }
    
    int moves[64][2];
    int moveCount = 0;
    int i,j;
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
            int skipMove[2] = {-1, -1};
            TreeNode* skipNode = createNode(node->board, 1-node->player, skipMove);
            node->children[node->childCount++] = skipNode;
        }
        return;
    }
    
    // 为每个走法创建子节点
    int x,y;
    for (i = 0; i < moveCount; i++) {
        int newBoard[8][8];
        for (x = 0; x < 8; x++)
            for (y = 0; y < 8; y++)
                newBoard[x][y] = node->board[x][y];
        
        makeMove(newBoard, moves[i][0], moves[i][1], node->player);
        node->children[node->childCount++] = createNode(newBoard, 1-node->player, moves[i]);
    }
}

// 递归构建树，直到游戏结束
void buildTree(struct TreeNode* node) {
    // 如果游戏已结束，不再构建
    if (isGameOver(node->board)) {
        return;
    }
    
    expandNode(node);
    
    int i;
    for (i = 0; i < node->childCount; i++) {
        buildTree(node->children[i]);
    }
} 

// 计算节点价值（MinMax）
int computeValue(struct TreeNode *node) { 
   
    if (node->childCount == 0) { //如果接下来没有子节点，那么游戏结束，返回黑棋子数 
        int black;
		black=countBlack(node->board);
    
      if (node->player == 1) { // 当前玩家是黑棋
	  return black;
        } else { // 当前玩家是白棋
            return -black;
        }
    
    }
    
    int i;
    
        int maxVal = -1000; 
        for (i = 0; i < node->childCount; i++) {
            int val = computeValue(node->children[i]);
            
            
            if (val > maxVal)
			   maxVal = val;
        }
        return maxVal;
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
    int i,j;

    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
           if(scanf("%d", &initialBoard[i][j])!=1){  //输入棋局 
              printf("输入格式错误！\n");
                return 1;
            }
            if (initialBoard[i][j] == -1) emptyCount++;
        }
    }
    
//    // 验证输入
//    if (emptyCount != 4) {
//        printf("警告：棋盘有%d个空格，但要求是4个空格\n", emptyCount);
//        printf("程序将继续运行，但性能可能受影响\n");
//    }

    // 创建根节点
    int rootMove[2] = {-1, -1};
    int firstplayer=1;  //可以选择黑棋1or白棋0先 
    
    int hasBlackMove=0;
	int hasWhiteMove=0;
	 for (i = 0; i < 8 && (!hasBlackMove || !hasWhiteMove); i++) {
        for (j = 0; j < 8; j++) {
            if (initialBoard[i][j] == -1) {
                if (!hasBlackMove && canMove(initialBoard, i, j, 1)) hasBlackMove = 1;
                if (!hasWhiteMove && canMove(initialBoard, i, j, 0)) hasWhiteMove = 1;
            }
        }
    }
    
     if (!hasBlackMove && hasWhiteMove) {
        firstplayer = 0;
    }
    
    struct TreeNode* root = createNode(initialBoard, firstplayer, rootMove);
    
    // 构建博弈树
    buildTree(root);
    
    // 计算最佳值
    int result = computeValue(root);
    
    printf("%d\n", result);
    
    // 释放内存
    freeTree(root);
    
    return 0;
}
