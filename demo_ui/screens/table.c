#include "table.h"
CTP Head_Init(void)
{
    CTP head = malloc(sizeof(CT));
    if(head == NULL)
    {
        perror("头节点初始化失败");
        return NULL;
    }

    // 数据域赋值
    memset(head->imgname, 0, sizeof(head->imgname));

    // 指针域赋值
    head->next = head;
    head->prve = head;

    return head;
}

bool Add_Node(CTP head, const char *imgname)
{
    if (head == NULL || imgname == NULL) {
        perror("输入无效");
        return false;
    }

    CTP new_node = malloc(sizeof(CT));
    if(new_node == NULL)
    {
        perror("添加新节点失败");
        return false;
    }

    strncpy(new_node->imgname, imgname, MAX_NAME_LENGTH - 1);
    new_node->imgname[MAX_NAME_LENGTH - 1] = '\0'; // 确保字符串以 null 结尾

    new_node->prve = head;   // 头插法
    new_node->next = head->next;
    head->next->prve = new_node;
    head->next = new_node;

    return true;
}

bool Print_Table(CTP head)
{
    if (head == NULL) {
        perror("链表为空");
        return false;
    }

    for(CTP p = head->next; p != head; p = p->next)
    {
        puts(p->imgname);
    }
    return true;
}

