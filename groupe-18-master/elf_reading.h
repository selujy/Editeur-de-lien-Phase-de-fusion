#ifndef _ELF_READING_H_
#define _ELF_READING_H_

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "elf_tostring.h"
#include "elf_get.h"

/*Sert pour la table des symbols*/
typedef enum
{
    S_NOTYPE = 0,
    S_OBJECT = 1,
    S_FUNC = 2,
    S_SECTION = 3,
    S_FILE = 4,
    S_LOPROC = 13,
    S_HIPROC = 15
} symb_type;

/*Check si le fichier f est un fichier ELF => renvoie 1, sinon 0*/
int is_ELF(FILE *f);

/*Affichage de l'en-tete d'un fichier ELF 32 bits Big Endian*/
void p_header(Elf32_Ehdr elf_h);

/*Affichage de la table des sections d'un fichier ELF*/
void p_SectionTable(FILE *f, Elf32_Shdr *elf_sh, Elf32_Ehdr elf_h);

/*Affichage du contenu d'une section choisie par son nom ou numero d'un fichier ELF*/
void p_Section(FILE *f, Elf32_Shdr *elf_sh, Elf32_Ehdr elf_h, int num);

/*Affichage du contenu de toutes les sections d'un fichier ELF*/
void p_AllSections(FILE *f, Elf32_Shdr *elf_sh, Elf32_Ehdr elf_h);

/*Affichage de la table des symbols d'un fichier ELF*/
void p_SymbolTable(FILE *f, Elf32_Shdr *tab, Elf32_Ehdr elf_h, Elf32_Sym *elf_st);

void p_SectionTable_info(Elf32_Shdr *elf_sh, Elf32_Ehdr elf_h);

/*Affichage des tables de reimplantation si presente*/
// je parcours tous les entetes pour trouver ceux avec rel ou rela pour ensuite trouver leurs symboles
void p_ReimplantationTable(FILE *f, Elf32_Shdr *elf_sh, Elf32_Ehdr elf_h, Elf32_Sym *elf_st, RelGroup *elf_rel, int nb_rel_group);

#endif