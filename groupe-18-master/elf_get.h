#ifndef _ELF_GET_H_
#define _ELF_GET_H_
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include "elf_tostring.h"
#include "util.h"

typedef size_t (*readBeOrLe)(void *, size_t, size_t, FILE *);
typedef struct RelGroup{
    Elf32_Rel *rel;
    int id_section;
    int nb_rel;
}RelGroup;

/*Fread adapté pour transformer directement le buffer en little-endian*/
size_t fread_bigTOlittl(void *buffer, size_t blocSize, size_t blocCount, FILE *stream);

/*Choisis la bonne fonction de lecture en fonction de la convention BE ou LE utilisé par la machine*/
readBeOrLe choose_fread();

/*Libere la mémoire allouée pour les structures de relocation*/
void free_elf_rel(RelGroup *rel_group, int nb_rel_group);

/*Alloue et remplis les sections de *elf_sh à partir de f (elf_sh est un pointeur de tableau contenant des sections)*/
void set_sectionTable(FILE *f, Elf32_Shdr **elf_sh, Elf32_Ehdr *elf_h);

/*Alloue et remplis elf_h à partir de f*/
void set_elfHeader(FILE *f, Elf32_Ehdr *elf_h);

/*Alloue et remplis les symboles de *elf_st à partir de f (elf_st est un pointeur de tableau contenant des symboles)*/
void set_elfSym(FILE *f, Elf32_Shdr *elf_sh, Elf32_Ehdr elf_h, Elf32_Sym **elf_st);

/*Alloue et remplis les relocations de **rel_group à partir de f (rel_group est un pointeur de tableau contenant des groupes de relocations)*/
void set_elfRel(FILE *f, Elf32_Shdr *elf_sh, Elf32_Ehdr elf_h, RelGroup **rel_group, int *nb_rel_group);
#endif