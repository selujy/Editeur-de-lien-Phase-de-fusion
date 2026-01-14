#ifndef _FUSION_H_
#define _FUSION_H_

#include "elf_tostring.h"
#include "elf_get.h"

typedef struct renumerotation{
    int ind_b4;
    int ind_aftr;
    uint32_t size_b4;
}new_num;

/*Fonctions de fusion pour les differentes fusion de deux fichiers elf*/

int detect_SameSectionType(const char *name,uint32_t type,FILE *f1,Elf32_Shdr *s1,Elf32_Ehdr h1);

void concat(FILE *out,uint32_t out_off,FILE *obj1,uint32_t obj1_off,size_t S_size1,FILE *obj2,uint32_t obj2_off,size_t S_size2);

new_num *init_list(int nbElem);

new_num* fusion_Section(FILE *out,Elf32_Shdr *out_sh,int *len_out_sh,char *str_shstrtab,FILE *obj1,Elf32_Shdr *s1,Elf32_Ehdr h1,FILE *obj2,Elf32_Shdr *s2,Elf32_Ehdr h2);

int detect_SameSymbolBind(const char *name,uint32_t bind,FILE *f1,Elf32_Shdr *sh1,Elf32_Sym *sy1,Elf32_Ehdr h1,int symbolNb);

int find_ind(new_num *l,int ind);

int construct_str(char *str,char *section_str,int len_sh);

void cpy_Symb(Elf32_Sym *out,Elf32_Sym *symtab,int n);

void append(int *l,int *i,int e);

new_num *fusion_Symboltable(Elf32_Sym *out_sy,Elf32_Shdr *out_sh,int *len_out_sh,char *strtab,int *len_strtab,new_num *NUMSection,FILE *obj1,Elf32_Shdr *sh1,Elf32_Sym *sy1,int NbSymbol1,Elf32_Ehdr h1,FILE *obj2,Elf32_Shdr *sh2,Elf32_Sym *sy2,int maxSymbol_obj2,Elf32_Ehdr h2);

void fusion_RelocationTables(RelGroup **out_rel, int *nb_rel_group_out, FILE *f1,Elf32_Ehdr h1, RelGroup *rel1, int nb_rel_group1, Elf32_Shdr *sh1,FILE *f2, Elf32_Ehdr h2, RelGroup *rel2, int nb_rel_group2, Elf32_Shdr *sh2 , new_num *NUMSection, new_num *NUMSymbol);
#endif
