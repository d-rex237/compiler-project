#ifndef CFG_H
#define CFG_H

#define MAX_BLOCKS 500

typedef struct {
    int first, last;     /* instruction range of the block, both included  */
    int succ[2];         /* successor blocks; for an if: [0]=jump, [1]=fall */
    int nsucc;           /* how many successors (0, 1 or 2)                 */
} Block;

extern Block blocks[MAX_BLOCKS];
extern int   nblocks;

void find_blocks(void);                 /* basic_blocks.c: split the TAC    */
void build_cfg(void);                   /* cfg.c: connect the blocks        */
void print_blocks(void);                /* cfg.c: the --blocks flag         */
void write_cfg_dot(const char *path);   /* cfg_dot.c: the --cfg flag        */

#endif