#include "code_generation.h"
void generate_expression (AST *node) {
  switch (node->type) {
    case AST_PSEUDOASM:
      /* for operand if operand->next */
      /* generate_expression(operand); */
      printf("addi sp, sp, -16\n");
      printf("sd a0, 8(sp)\n");
      for(int i=operand_counter-1;i>=0;i--){
        printf("ld t%d, 8(sp)\n",i);
      }
      printf("%s a0, ", instruction);
      for (int i=0;i<operand_counter;i++){
        if (i == operand_counter - 1)
          printf("t%d\n",i);
        else printf("t%d, ",i);
      }
      break;
  }
}
