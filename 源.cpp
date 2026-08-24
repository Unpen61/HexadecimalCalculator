/*
 * 项目名称：十六进制计算器
 * 功能描述：实现十六进制双目四则运算、复杂表达式计算、括号、取余、平方运算
 * 开发语言：C语言
 * 开发环境：Visual Studio 2022
 * 编写人员：组长：彭米鑫，组员B：裴翎成，组员C：陈俊儒
 * 日期：2026年06月10日
 */

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

/* 字符串最大长度 */
#define MAX_LEN 1000

/* 合法十六进制字符集合 */
const char HEX_CHAR[] = "0123456789ABCDEFabcdef";

// ========================= 核心工具函数声明 （组长）=========================
/**
 * @brief 判断单个字符是否为合法十六进制字符
 * @param ch 待判断字符
 * @return 1=合法  0=非法
 */
int isHexChar(char ch);

/**
 * @brief 判断字符串是否为合法十六进制数
 * @param str 待判断字符串
 * @return 1=合法  0=非法
 */
int isHexNumber(const char str[]);

/**
 * @brief 去除字符串中的所有空格
 * @param src 原字符串
 * @param dest 存储去除空格后的字符串
 */
void delSpace(const char src[], char dest[]);

/**
 * @brief 十六进制字符串转换为对应数值(0~15)
 * @param hexStr 十六进制字符串
 * @param result 存储转换结果的指针
 * @return 0=成功, -1=失败
 */
int hexStrToNum(const char* hexStr, long long* result);

/**
 * @brief 十进制转十六进制字符串
 * @param dec 十进制数值
 * @param buf 输出缓冲区
 * @return 转换后的字符串
 */
char* DecToHex(long long dec, char buf[]);

// ========================= 模块B：双目四则运算（组员B） =========================
/**
 * @brief 十六进制加法
 * @param h1 操作数1
 * @param h2 操作数2
 * @param res 结果
 */
void hexAdd(char h1[], char h2[], char res[]);

/**
 * @brief 十六进制减法
 * @param h1 被减数
 * @param h2 减数
 * @param res 结果
 */
void hexSub(char h1[], char h2[], char res[]);

/**
 * @brief 十六进制乘法
 * @param h1 操作数1
 * @param h2 操作数2
 * @param res 结果
 */
void hexMul(char h1[], char h2[], char res[]);

/**
 * @brief 十六进制除法
 * @param h1 被除数
 * @param h2 除数
 * @param res 结果
 */
void hexDiv(char h1[], char h2[], char res[]);

/**
 * @brief 十六进制取余
 * @param h1 被除数
 * @param h2 除数
 * @param res 余数
 */
void hexMod(char h1[], char h2[], char res[]);

// ========================= 模块C：复杂表达式计算（组员C） =========================
/**
 * @brief 表达式计算，支持加减乘除% 和平方^运算
 * @param expr 待计算的表达式字符串
 * @param res 结果（十六进制）
 */
void calcExpression(char expr[], char res[]);

// ========================= 主菜单实现（组长） =========================

/**
 * @brief 判断单个字符是否为合法十六进制字符
 * @param ch 待判断字符
 * @return 1=合法, 0=非法
 */
int isHexChar(char ch)
{
    if ((ch >= '0' && ch <= '9')
        || (ch >= 'A' && ch <= 'F')
        || (ch >= 'a' && ch <= 'f'))
    {
        return 1;
    }
    return 0;
}

/**
 * @brief 判断字符串是否为合法十六进制数（支持负数）
 * @param str 待判断字符串
 * @return 1=合法, 0=非法
 */
int isHexNumber(const char str[])
{
    int i;
    int len = (int)strlen(str);
    int start = 0;
    
    /* 处理负数：允许第一个字符为'-' */
    if (len > 0 && str[0] == '-') {
        start = 1;
    }
    
    /* 至少要有一个数字 */
    if (start >= len) {
        return 0;
    }
    
    for (i = start; i < len; i++)
    {
        if (!isHexChar(str[i]))
        {
            return 0;
        }
    }
    return 1;
}

/**
 * @brief 去除字符串中的所有空格、换行符和回车符
 * @param src 原字符串
 * @param dest 存储去除空格后的字符串
 */
void delSpace(const char src[], char dest[])
{
    int i = 0;
    int j = 0;
    
    while (src[i] != '\0')
    {
        if (src[i] != ' ' && src[i] != '\n' && src[i] != '\r')
        {
            dest[j] = src[i];
            j++;
        }
        i++;
    }
    dest[j] = '\0';
}

/**
 * @brief 十六进制字符串转换为对应数值（支持负数）
 * @param hexStr 十六进制字符串
 * @param result 存储转换结果的指针
 * @return 0=成功, -1=失败
 */
int hexStrToNum(const char* hexStr, long long* result)
{
    *result = 0;
    int len = (int)strlen(hexStr);
    int negative = 0;
    int start = 0;
    
    /* 处理负数 */
    if (len > 0 && hexStr[0] == '-') {
        negative = 1;
        start = 1;
    }
    
    /* 至少要有一个数字 */
    if (start >= len) {
        printf("错误：缺少操作数\n");
        return -1;
    }
    
    for (int i = start; i < len; i++) {
        char ch = hexStr[i];
        int val;
        
        if (isdigit(ch)) {
            val = ch - '0';
        }
        else if (ch >= 'a' && ch <= 'f') {
            val = ch - 'a' + 10;
        }
        else if (ch >= 'A' && ch <= 'F') {
            val = ch - 'A' + 10;
        }
        else {
            printf("错误：非法字符\n");
            return -1;
        }
        *result = (*result) * 16 + val;
    }
    
    /* 如果是负数，返回负值 */
    if (negative) {
        *result = -(*result);
    }
    
    return 0;
}

/**
 * @brief 十进制数值转换为十六进制字符串
 * @param dec 十进制数值
 * @param buf 输出缓冲区
 * @return 转换后的字符串
 */
char* DecToHex(long long dec, char buf[])
{
    const char hexTab[] = "0123456789ABCDEF";
    int idx = 0;
    unsigned int num = (unsigned int)dec;
    int negative = 0;
    
    /* 处理负数 */
    if (dec < 0) {
        negative = 1;
        dec = -dec;
        num = (unsigned int)dec;
    }
    
    if (num == 0)
    {
        buf[idx++] = '0';
        buf[idx] = '\0';
        return buf;
    }
    
    while (num > 0)
    {
        buf[idx++] = hexTab[num % 16];
        num /= 16;
    }
    
    /* 如果是负数，加上负号 */
    if (negative) {
        buf[idx++] = '-';
    }
    
    buf[idx] = '\0';
    
    /* 反转字符串 */
    int l = 0, r = idx - 1;
    while (l < r)
    {
        char t = buf[l];
        buf[l] = buf[r];
        buf[r] = t;
        l++; r--;
    }
    return buf;
}

// ========================= 模块B：双目四则运算（组员B） =========================
/**
 * @brief 十六进制加法
 * @param h1 操作数1
 * @param h2 操作数2
 * @param res 结果
 */
void hexAdd(char h1[], char h2[], char res[])
{
    long long decNum1, decNum2;
    
    if (hexStrToNum(h1, &decNum1) != 0)
    {
        strcpy(res, "错误");
        return;
    }
    
    if (hexStrToNum(h2, &decNum2) != 0)
    {
        strcpy(res, "错误");
        return;
    }
    
    long long sum = decNum1 + decNum2;
    DecToHex(sum, res);
}

/**
 * @brief 十六进制减法
 * @param h1 被减数
 * @param h2 减数
 * @param res 结果
 */
void hexSub(char h1[], char h2[], char res[])
{
    long long decNum1, decNum2;
    
    if (hexStrToNum(h1, &decNum1) != 0)
    {
        strcpy(res, "错误");
        return;
    }
    
    if (hexStrToNum(h2, &decNum2) != 0)
    {
        strcpy(res, "错误");
        return;
    }
    
    long long diff = decNum1 - decNum2;
    DecToHex(diff, res);
}

/**
 * @brief 十六进制乘法
 * @param h1 操作数1
 * @param h2 操作数2
 * @param res 结果
 */
void hexMul(char h1[], char h2[], char res[])
{
    long long decNum1, decNum2;
    
    if (hexStrToNum(h1, &decNum1) != 0)
    {
        strcpy(res, "错误");
        return;
    }
    
    if (hexStrToNum(h2, &decNum2) != 0)
    {
        strcpy(res, "错误");
        return;
    }
    
    long long product = decNum1 * decNum2;
    DecToHex(product, res);
}

/**
 * @brief 十六进制除法
 * @param h1 被除数
 * @param h2 除数
 * @param res 商
 */
void hexDiv(char h1[], char h2[], char res[])
{
    long long decNum1, decNum2;
    
    if (hexStrToNum(h1, &decNum1) != 0)
    {
        strcpy(res, "错误");
        return;
    }
    
    if (hexStrToNum(h2, &decNum2) != 0)
    {
        strcpy(res, "错误");
        return;
    }
    
    if (decNum2 == 0)
    {
        printf("错误：除数不能为0\n");
        strcpy(res, "错误");
        return;
    }
    
    long long quotient = decNum1 / decNum2;
    DecToHex(quotient, res);
}

/**
 * @brief 十六进制取余
 * @param h1 被除数
 * @param h2 除数
 * @param res 余数
 */
void hexMod(char h1[], char h2[], char res[])
{
    long long decNum1, decNum2;
    
    if (hexStrToNum(h1, &decNum1) != 0)
    {
        strcpy(res, "错误");
        return;
    }
    
    if (hexStrToNum(h2, &decNum2) != 0)
    {
        strcpy(res, "错误");
        return;
    }
    
    if (decNum2 == 0)
    {
        printf("错误：除数不能为0\n");
        strcpy(res, "错误");
        return;
    }
    
    long long remainder = decNum1 % decNum2;
    DecToHex(remainder, res);
}

// ========================= 菜单1：双目运算 （组长）=========================
void menuTwoOp()
{
    char expr[MAX_LEN] = {0};
    char exprNoSpace[MAX_LEN] = {0};
    char num1[MAX_LEN] = {0}, num2[MAX_LEN] = {0};
    char res[MAX_LEN] = {0};
    char op = '\0';
    int opPos = -1;
    int i, len;

    printf("\n===== 双目运算 =====\n");
    printf("示例：A3BD + 33DA\n");
    printf("示例：-FF + 10（支持负数）\n");
    printf("请输入表达式：");
    fgets(expr, MAX_LEN, stdin);

    // 1. 去除空格
    delSpace(expr, exprNoSpace);
    len = (int)strlen(exprNoSpace);

    // 2. 查找运算符位置（跳过第一个可能为负号的'-'）
    for (i = 1; i < len; i++)
    {
        if (exprNoSpace[i] == '+' || exprNoSpace[i] == '-'
            || exprNoSpace[i] == '*' || exprNoSpace[i] == '/')
        {
            op = exprNoSpace[i];
            opPos = i;
            break;
        }
    }

    if (opPos == -1)
    {
        printf("错误：未找到 + - * / 运算符\n");
        return;
    }

    // 3. 分离两个操作数
    strncpy(num1, exprNoSpace, opPos);
    num1[opPos] = '\0';
    strcpy(num2, exprNoSpace + opPos + 1);

    // 验证操作数合法性
    if (!isHexNumber(num1) || !isHexNumber(num2))
    {
        printf("错误：操作数必须是合法的十六进制数\n");
        return;
    }

    // 检查除数为0
    if (op == '/' && strcmp(num2, "0") == 0)
    {
        printf("错误：除数不能为0\n");
        return;
    }

    // 4. 执行运算
    switch (op)
    {
    case '+':
        hexAdd(num1, num2, res);
        break;
    case '-':
        hexSub(num1, num2, res);
        break;
    case '*':
        hexMul(num1, num2, res);
        break;
    case '/':
        hexDiv(num1, num2, res);
        break;
    default:
        printf("错误：未知运算符\n");
        return;
    }

    // 输出结果
    printf("结果：%s\n", res);
}

// ========================= 菜单2：表达式计算 （组长）=========================
void menuExpr()
{
    char expr[MAX_LEN] = {0};
    char exprNoSpace[MAX_LEN] = {0};
    char res[MAX_LEN] = {0};

    printf("\n===== 表达式计算 =====\n");
    printf("支持运算符：+-*/%%^ 支持括号\n");
    printf("示例：(1A3BD + 33DA) * 898B - 39AD / 2\n");
    printf("示例：-FF + 10（支持负数）\n");
    printf("请输入表达式：");
    fgets(expr, MAX_LEN, stdin);

    // 去除空格
    delSpace(expr, exprNoSpace);
    // 调用模块C计算
    calcExpression(exprNoSpace, res);
    // 输出结果
    printf("结果：%s\n", res);
}

// ========================= 主菜单 （组长）=========================
void showMainMenu()
{
    printf("\n==================== 十六进制计算器 =====================\n");
    printf("1. 双目运算 (+ - * /)\n");
    printf("2. 表达式计算 (支持括号和扩展运算)\n");
    printf("0. 退出程序\n");
    printf("========================================================\n");
    printf("请选择操作(0~2)：");
}

// ========================= 表达式计算模块 (组员C)=========================
#define MAX_OP_STACK 1000
#define MAX_NUM_STACK 1000
#define STR_LEN 128

// 全局栈
char opStack[MAX_OP_STACK];
int topOp = -1;
char numStack[MAX_NUM_STACK][STR_LEN];
int topNum = -1;

// 获取运算符优先级
int getPriority(char op)
{
    if (op == '(') return 0;
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/' || op == '%') return 2;
    if (op == '^') return 3;
    return -1;
}

// 压入运算符栈
int pushOp(char ch)
{
    if (topOp >= MAX_OP_STACK - 1)
    {
        printf("错误：运算符栈溢出\n");
        return 0;
    }
    int curIdx = ++topOp;
    opStack[curIdx] = ch;
    return 1;
}

// 弹出运算符栈
char popOp()
{
    if (topOp < 0)
        return '\0';
    int curIdx = topOp--;
    return opStack[curIdx];
}

// 压入数字栈
int pushNum(const char* numStr)
{
    if (numStr == NULL)
        return 0;
    if (topNum >= MAX_NUM_STACK - 1)
    {
        printf("错误：数字栈溢出\n");
        return 0;
    }
    int curIdx = ++topNum;
    strncpy(numStack[curIdx], numStr, STR_LEN - 1);
    numStack[curIdx][STR_LEN - 1] = '\0';
    return 1;
}

// 弹出数字栈
char* popNum()
{
    if (topNum < 0)
        return NULL;
    int curIdx = topNum--;
    if ((int)strlen(numStack[curIdx]) >= STR_LEN - 1)
    {
        printf("错误：数字长度超过限制\n");
        return NULL;
    }
    return numStack[curIdx];
}

// 十六进制转十进制long
long hex2dec(const char* hexStr)
{
    return strtol(hexStr, NULL, 16);
}

// 十进制转十六进制字符串
void dec2hex(long val, char* buf, int bufLen)
{
    memset(buf, 0, bufLen);
    if (bufLen < 2) return;
    if (val < 0) {
        sprintf(buf, "-%llX", -(long long)val);
    }
    else {
        sprintf(buf, "%llX", (long long)val);
    }
}

// 计算两个数
int calcTwoNum(const char* naStr, const char* nbStr, char op, char* resBuf, int bufLen)
{
    long a = hex2dec(naStr);
    long b = hex2dec(nbStr);
    long ans;

    switch (op)
    {
    case '+': ans = a + b; break;
    case '-': ans = a - b; break;
    case '*': ans = a * b; break;
    case '/':
        if (b == 0)
        {
            printf("错误：除数不能为0\n");
            return 0;
        }
        ans = a / b;
        break;
    case '%':
        if (b == 0)
        {
            printf("错误：除数不能为0\n");
            return 0;
        }
        ans = a % b;
        break;
    case '^': ans = a * a; break;
    default:
        printf("错误：未知运算符\n");
        return 0;
    }

    dec2hex(ans, resBuf, bufLen);
    return 1;
}

// 表达式计算主函数
int calculateExpr(const char* expr, char* finalResult, int resBufSize)
{
    topOp = -1;
    topNum = -1;
    char tempNum[STR_LEN];
    memset(tempNum, 0, sizeof(tempNum));
    int numIdx = 0;
    int lastWasOp = 1;

    int len = (int)strlen(expr);
    for (int i = 0; i < len; i++)
    {
        char c = expr[i];
        if (isspace(c)) continue;

        if (isxdigit(c))
        {
            tempNum[numIdx++] = c;
            tempNum[numIdx] = '\0';
            lastWasOp = 0;
        }
        else if (c == '(')
        {
            pushOp(c);
            numIdx = 0;
            memset(tempNum, 0, sizeof(tempNum));
            lastWasOp = 1;
        }
        else if (c == ')')
        {
            if (numIdx > 0)
            {
                pushNum(tempNum);
                numIdx = 0;
                memset(tempNum, 0, sizeof(tempNum));
            }

            while (1)
            {
                char op = popOp();
                if (op == '(' || op == '\0') break;

                char* nb = popNum();
                char* na = popNum();
                if (na == NULL || nb == NULL)
                {
                    printf("错误：表达式格式错误\n");
                    return 0;
                }

                char tempRes[STR_LEN];
                if (!calcTwoNum(na, nb, op, tempRes, sizeof(tempRes)))
                    return 0;
                pushNum(tempRes);
            }
            lastWasOp = 0;
        }
        else if (c == '+' || c == '-' || c == '*' || c == '/' || c == '%' || c == '^')
        {
            if (c == '-' && lastWasOp)
            {
                tempNum[numIdx++] = '-';
                tempNum[numIdx] = '\0';
            }
            else
            {
                if (numIdx > 0)
                {
                    pushNum(tempNum);
                    numIdx = 0;
                    memset(tempNum, 0, sizeof(tempNum));
                }

                while (topOp >= 0 && getPriority(opStack[topOp]) >= getPriority(c))
                {
                    char op = popOp();
                    char* nb = popNum();
                    char* na = popNum();
                    if (na == NULL || nb == NULL)
                    {
                        printf("错误：表达式格式错误\n");
                        return 0;
                    }

                    char tempRes[STR_LEN];
                    if (!calcTwoNum(na, nb, op, tempRes, sizeof(tempNum)))
                        return 0;
                    pushNum(tempRes);
                }

                pushOp(c);
                lastWasOp = 1;
            }
        }
        else
        {
            printf("错误：非法字符 %c\n", c);
            return 0;
        }
    }

    if (numIdx > 0)
    {
        pushNum(tempNum);
    }

    while (topOp >= 0)
    {
        char op = popOp();
        char* nb = popNum();
        char* na = popNum();
        if (na == NULL || nb == NULL)
        {
            printf("错误：表达式格式错误\n");
            return 0;
        }

        char tempRes[STR_LEN];
        if (!calcTwoNum(na, nb, op, tempRes, sizeof(tempRes)))
            return 0;
        pushNum(tempRes);
    }

    if (topNum != 0)
    {
        printf("错误：表达式格式错误\n");
        return 0;
    }

    strncpy(finalResult, numStack[0], resBufSize - 1);
    finalResult[resBufSize - 1] = '\0';
    return 1;
}

// 表达式计算入口函数
void calcExpression(char expr[], char res[])
{
    char finalResult[MAX_LEN] = {0};
    if (calculateExpr(expr, finalResult, sizeof(finalResult)))
    {
        strcpy(res, finalResult);
    }
    else
    {
        strcpy(res, "计算失败");
    }
}

// ========================= 主函数 （组长）=========================
int main()
{
    int choice;
    char flushBuf[MAX_LEN] = {0};

    system("cls");
    printf("========== 十六进制计算器 ==========\n");

    while (1)
    {
        showMainMenu();
        (void)scanf("%d", &choice);
        (void)getchar();

        switch (choice)
        {
        case 1:
            menuTwoOp();
            break;
        case 2:
            menuExpr();
            break;
        case 0:
            printf("\n程序退出\n");
            return 0;
        default:
            printf("错误：请输入 0~2 之间的数字\n");
            break;
        }

        printf("\n按回车继续...");
        fgets(flushBuf, MAX_LEN, stdin);
        system("cls");
    }

    return 0;
}