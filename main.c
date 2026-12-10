#include <stdio.h>
#include "rbt.h"

void print_menu(void)
{
    printf("1.Create a tree\n2.Display\n3.Search a node\n4.Find Maximum node in Tree\n5.Find Minimum node in Tree\n6.Deletion\n7.Delete Minimum node\n8.Delete Maximum Node\n9.Exit\n");
}

int main()
{
    rbt_node *root = NULL;      
    rbt_node *found;
    int choice, item;
    char ch;
    while (1)
    {
        print_menu();
        printf("Enter the choice : ");
        if (scanf("%d", &choice) != 1)
            break;
        switch (choice)
        {
            case 1:
                do
                {
                    printf("Enter the element : ");
                    scanf("%d", &item);
                    if (insert(&root, item) == FAILURE)
                        printf("Insert failed (duplicate or no memory)\n");
                    printf("Do u want to contiune(y/n) : ");
                    scanf(" %c", &ch);
                    printf("\n");
                } while (ch == 'y' || ch == 'Y');
                break;

            case 2:
                printf("Display");
                dispaly(root);
                break;

            case 3:
                printf("Enter the element which u want to search from the red black tree : ");
                scanf("%d", &item);
                if (search(&root, item, &found) == SUCCESS)
                    printf("Node is found  (%d)--(%s->%d)\n", found->key,
                           color_name(found->node_color), found->node_color);
                else
                    printf("Node not found\n");
                break;

            case 4:
                if (maximum(&root, &item) == SUCCESS)
                {
                    search(&root, item, &found);
                    printf("Maximum node in the given Red Black Tree is : (%d)--(%s->%d)\n",
                           found->key, color_name(found->node_color), found->node_color);
                }
                else
                    printf("Tree is empty\n");
                break;

            case 5:
                if (minimum(&root, &item) == SUCCESS)
                {
                    search(&root, item, &found);
                    printf("Minimum node in the given Red Black Tree is : (%d)--(%s->%d)\n",
                           found->key, color_name(found->node_color), found->node_color);
                }
                else
                    printf("Tree is empty\n");
                break;

            case 6:
                printf("Enter the node which u want to delete: ");
                scanf("%d", &item);
                if (del_node(&root, item) == FAILURE)
                    printf("Node not found / tree empty\n");
                break;

            case 7:
                printf("Tree Before deleting the minimum node:\n");
                dispaly(root);
                if (del_min(&root) == SUCCESS)
                {
                    printf("Tree After deleting the minimum node:\n");
                    dispaly(root);
                }
                break;

            case 8:
                printf("Tree Before deleting the maximum node:\n");
                dispaly(root);
                if (del_max(&root) == SUCCESS)
                {
                    printf("Tree After deleting the maximum node\n");
                    dispaly(root);
                }
                break;

            case 9:
                destroy(&root);
                return 0;

            default:
                printf("Invalid choice\n");
        }
    }
    destroy(&root);
    return 0;
}