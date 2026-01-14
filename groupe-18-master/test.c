#include <stdio.h>
#include <getopt.h>
#include "elf_get.h"
// #include "fusion.h"
#include "elf_reading.h"


void help(){
    fprintf(stderr,"Usage: test <option> elf-file\n"
 "Display information about the contents of ELF format files\n"
 "Options are:\n"
  "-h                     Display the ELF file header\n"
  "-S                     Display the sections header (Table Version)\n"
  "-x                     Dump the contents of section <number> as bytes"
  "-s                     Display the symbol table\n"
  "-r                     Display the relocations (if present)\n"
  "-a                     Display all the sections (used for -x tests)\n"
  );
}

void fun_opt(int flag_s,int flag_x,int flag_h, \
    int flag_S,int flag_r,int flag_a, FILE *f, Elf32_Ehdr elf_h, \
    Elf32_Shdr *elf_sh,Elf32_Sym *elf_st,RelGroup* elf_rel, int nb_rel_group,int num){
    if(flag_s) p_SymbolTable(f,elf_sh,elf_h,elf_st);
    if(flag_x) p_Section(f,elf_sh,elf_h,num);
    if(flag_h) p_header(elf_h);
    if(flag_r) p_ReimplantationTable(f,elf_sh,elf_h,elf_st,elf_rel,nb_rel_group);
    if(flag_S) p_SectionTable(f,elf_sh,elf_h);  
    if(flag_a) p_AllSections(f,elf_sh,elf_h);
}

int main(int argc, char **argv){
    int opt;
    int flag_s = 0;
    int flag_x = 0;
    int flag_h = 0;
    int flag_S = 0;
    int flag_r = 0;
    int flag_a = 0; // pour les tests automatiques

    void (*f_opt)(int ,int ,int , int ,int ,int , FILE *, Elf32_Ehdr , Elf32_Shdr *,Elf32_Sym *, RelGroup *, int, int);
    int num=-1;
    Elf32_Shdr *s = NULL;
    Elf32_Ehdr elf_h = {0}; //initialisation a zero
    Elf32_Sym *elf_st = NULL;
    RelGroup *elf_rel = NULL;
    int nb_rel_group =0;

    if(argc < 2){
        help();
        return 1; // Code d'erreur si pas assez d'argument
    }

    while((opt=getopt(argc,argv,"hSx:sra"))!= -1){        
    switch(opt){
            case 'h':
                flag_h = 1;
                break;
            case 'S':
                flag_S = 1;
                break;
            case 'x':
                flag_x = 1;
                num=atoi(optarg);
                break;
            case 's':
                flag_s = 1;
                break;
            case 'r':
                flag_r = 1;
                break;
            case 'a':
                flag_a = 1;
                break;
            default:
                fprintf(stderr, "Unrecognized option %s\n", argv[1]);
                help();
                return 2; // Code d'erreur si mauvaise opt
        }
    }
    if(optind < argc){
        FILE *f = fopen(argv[optind],"r");
        if(!f){
            fprintf(stderr,"No such file %s\n",argv[optind]);
            return 3; // Code d'erreur si le fichier n'a pas pu etre ouvert
        }
        if(flag_s || flag_h || flag_x || flag_a || flag_S || flag_r){
            /*INITIALISER Elf32_Ehdr *elf_h*/
            set_elfHeader(f,&elf_h);
        }
        if(flag_s || flag_x || flag_a || flag_S || flag_r){
            /*INITIALISER section *s*/
            set_sectionTable(f,&s,&elf_h);
        }
        if(flag_s || flag_r){
            /*INITIALISER Elf32_Sym *elf_st*/
            set_elfSym(f,s,elf_h,&elf_st);
        }if (flag_r){
            /*INITIALISER RelGroup *elf_rel*/
            set_elfRel(f,s,elf_h,&elf_rel,&nb_rel_group);
        }
        fun_opt(flag_s,flag_x,flag_h,flag_S,flag_r,flag_a,f, elf_h,s,elf_st,elf_rel,nb_rel_group,num);
        fclose(f);
        if(elf_st){
            free(elf_st);
        }
        if(s){
            free(s);
        }if(elf_rel){
            free_elf_rel(elf_rel,nb_rel_group);
        }

    }
    else{
        fprintf(stderr,"Required argument : elf-file\n");
        help();
        return 4; // Code d'erreur si il manque le fichier elf en arg
    }
    
    return 0;
}