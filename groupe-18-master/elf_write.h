#ifndef _ELF_WRITE_H_
#define _ELF_WRITE_H_

#include "elf_get.h"

/*Fonctions d'écriture des structures dans un fichier*/

void w_Header(FILE *out,Elf32_Ehdr *h);

void w_SectionTable(FILE *out, Elf32_Shdr *s, Elf32_Ehdr h);

void w_SymbolTable(FILE *out, Elf32_Sym *symtab, Elf32_Shdr symhdr );

void w_RelocationTables(FILE *out, RelGroup *rel_groups, int nb_rel_groups, Elf32_Shdr *out_sh, Elf32_Ehdr out_h);
#endif