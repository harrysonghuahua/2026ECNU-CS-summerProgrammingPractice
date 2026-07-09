#include <stdio.h>
#include <string.h>
#include <ctype.h>

// 忽略词列表（全部小写）
const char *ignored[] = {"the", "a", "an", "of", "for", "and"};
const int IGNORED_COUNT = 6;

// 判断一个单词（已转为小写）是否在忽略列表中
int isIgnoredWord(const char *word) {
    for (int i = 0; i < IGNORED_COUNT; i++) {
        if (strcmp(word, ignored[i]) == 0) {
            return 1;  // 是忽略词
        }
    }
    return 0;         // 不是忽略词
}

int main() {
    int T;
    scanf("%d", &T);
    getchar(); // 消耗掉第一行末尾的换行符，防止影响后面的 fgets

    for (int caseNo = 0; caseNo < T; caseNo++) {
        char line[105];        // 长度不超过100，留一点余量
        fgets(line, sizeof(line), stdin);

        // 去掉行尾的换行符（如果有）
        size_t len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') {
            line[len - 1] = '\0';
        }

        // 用 strtok 按空格分割单词
        char *word = strtok(line, " ");
        int count = 0;

        while (word != NULL) {
            // 将当前单词转为小写（方便比较）
            char lowerWord[105];
            int i;
            for (i = 0; word[i]; i++) {
                lowerWord[i] = tolower(word[i]);
            }
            lowerWord[i] = '\0';

            // 如果不在忽略列表，则计数
            if (!isIgnoredWord(lowerWord)) {
                count++;
            }

            // 继续分割下一个单词
            word = strtok(NULL, " ");
        }

        // 输出结果
        printf("case #%d:\n", caseNo);
        printf("%d\n", count);
    }

    return 0;
}