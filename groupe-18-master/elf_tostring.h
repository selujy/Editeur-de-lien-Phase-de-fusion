#ifndef _ELF_CONSTANT_H_
#define _ELF_CONSTANT_H_
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <elf.h>

// #define B4_HEADER 0
// #define HEADER_AFTR 0x34

/*
Fonctions de conversion des constantes ELF en chaînes de caractères
*/

const char *eiDataToString(uint8_t t);
const char *eiClassToString(uint8_t t);
const char *eiVersionToString(uint8_t t);
const char *elfTypeToString(int t);
const char *elfMachineToString(int t);
const char *eiOSABIToString(uint32_t t);

void sectionNameToString(FILE *f,char *buffer ,Elf32_Shdr *elf_sh, Elf32_Ehdr elf_h, int index);
const char *sectionTypeToString(uint32_t sh_type);
const char *sectionFlagsToString(uint32_t flags);

void symbolNameToString(FILE *f,char *buffer , Elf32_Shdr *elf_sh, Elf32_Ehdr elf_h, Elf32_Sym *elf_st, int index);
const char *symboleTypeToString(uint8_t type);
const char *symboleBindToString(uint8_t bind);
const char *symboleVisToString(uint8_t vis);
const char *symboleNdxToString(uint16_t ndx);

const char *relocTypeToString(uint32_t type);

/*Renvoie l'indice de la section <name> si cette section est introuvable
renvoie -1*/
int ind_Section(FILE *f,Elf32_Ehdr elf_h,Elf32_Shdr *elf_sh,char *name);

#endif


