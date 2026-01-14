#include <stdio.h>
#include <getopt.h>
#include "elf_get.h"
#include "fusion.h"
#include "elf_reading.h"
#include "elf_write.h"

int main(int argc, char **argv){
    FILE *in1 = fopen(argv[1],"r");
    FILE *in2 = fopen(argv[2],"r");
    FILE *out = fopen("out.o","w");
    if(!in1 || !in2 || !out) return 1;

    Elf32_Shdr *s1;
    Elf32_Ehdr elf_h1 = {0}; //initialisation a zero
    Elf32_Sym *sy1;
    RelGroup *rel_groups1;
    int nb_rel_groups1;

    Elf32_Shdr *s2;
    Elf32_Ehdr elf_h2 = {0}; //initialisation a zero
    Elf32_Sym *sy2;
    RelGroup *rel_groups2;
    int nb_rel_groups2;

    set_elfHeader(in1,&elf_h1);
    set_sectionTable(in1,&s1,&elf_h1);
    set_elfSym(in1,s1,elf_h1,&sy1);
    set_elfRel(in1,s1,elf_h1,&rel_groups1,&nb_rel_groups1);

    set_elfHeader(in2,&elf_h2);
    set_sectionTable(in2,&s2,&elf_h2);
    set_elfSym(in2,s2,elf_h2,&sy2);
    set_elfRel(in2,s2,elf_h2,&rel_groups2,&nb_rel_groups2);

    /*Init final header*/
    Elf32_Ehdr out_h = elf_h1;

    /*Start fusion with sections fusion*/
    int a,b,c,d;
    a = ind_Section(in1,elf_h1,s1,".shstrtab");
    b = ind_Section(in2,elf_h2,s2,".shstrtab");
    if(a == -1 || b == -1){
        fprintf(stderr,"No .shstrtab section");
        exit(1);
    }
    size_t size = s1[a].sh_size + s2[b].sh_size;
    char *shstrtab = malloc(size);
    Elf32_Shdr *out_sh = malloc(sizeof(Elf32_Shdr)*(elf_h1.e_shnum + elf_h2.e_shnum));
    int len_out_sh = 1;
    new_num *l = fusion_Section(out,out_sh,&len_out_sh,shstrtab,in1,s1,elf_h1,in2,s2,elf_h2);
    
    //La dernière section dans out_sh apres l'effet de bord de fusio_Section est shstrtab
    out_h.e_shstrndx = len_out_sh - 1;

    /*Ecriture de shstrtab*/
    fwrite(shstrtab,out_sh[len_out_sh-1].sh_size,1,out);

    /*Fusion des tables de symboles*/
    a = ind_Section(in1,elf_h1,s1,".strtab");
    b = ind_Section(in2,elf_h2,s2,".strtab");
    if(a == -1 && b == -1){
        fprintf(stderr,"No .strtab section");
        exit(1);
    }

    char *strtab = malloc(s1[a].sh_size + s2[b].sh_size);
    
    //Init of strtab with strtab from file in1
    fseek(in1,s1[a].sh_offset,SEEK_SET);
    int len_strtab = s1[a].sh_size;
    fread(strtab,len_strtab,1,in1);

    a = ind_Section(in1, elf_h1, s1, ".symtab");
    int NbSymbol_sy1 = s1[a].sh_size / s1[a].sh_entsize;

    a = ind_Section(in2, elf_h2, s2, ".symtab");
    int NbSymbol_sy2 = s2[a].sh_size / s2[a].sh_entsize;

    Elf32_Sym *out_symtab = malloc(sizeof(Elf32_Sym)*(NbSymbol_sy1 + NbSymbol_sy2));

    new_num *l2 = fusion_Symboltable(out_symtab,out_sh,&len_out_sh,strtab,&len_strtab,l,in1,s1,sy1,NbSymbol_sy1,elf_h1,in2,s2,sy2,NbSymbol_sy2,elf_h2);


    RelGroup *rel_groups;
    int nb_rel_groups = 0;

    fusion_RelocationTables(&rel_groups,&nb_rel_groups,in1,elf_h1,rel_groups1,nb_rel_groups1,s1,in2,elf_h2,rel_groups2,nb_rel_groups2,s2,l,l2);

    
    /*Ecriture de SYMTAB dans le fichier final*/
    w_SymbolTable(out,out_symtab,out_sh[len_out_sh-2]); //symtab est a l'avant dernière position

   
    /*Ecriture de strtab dans le fichier final*/
    fwrite(strtab,len_strtab,1,out);

    /*Ecriture SectionTable avec fonction de elf_write*/
    out_h.e_shnum = len_out_sh;
    out_h.e_shoff = ftell(out);
    w_SectionTable(out,out_sh,out_h);
    
    /*Complète le header final*/
    w_Header(out,&out_h);

    /*Ecriture des relocations*/
    w_RelocationTables(out, rel_groups, nb_rel_groups, out_sh, out_h);

    /*File out is complete*/


    /*Be free memory, be free !*/

    free(shstrtab);
    free(out_symtab);
    free(s1);
    free(s2);
    free(sy1);
    free(sy2);
    free(strtab);
    free(out_sh);
    free(l);
    free(l2);
    free_elf_rel(rel_groups1,nb_rel_groups1);
    free_elf_rel(rel_groups2,nb_rel_groups2);
    free_elf_rel(rel_groups,nb_rel_groups);

    fclose(in1);
    fclose(in2);
    fclose(out);
    return 0;
}