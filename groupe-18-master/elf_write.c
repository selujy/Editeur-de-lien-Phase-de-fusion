#include "elf_write.h"

//File supposed open and writable
void w_Header(FILE *out,Elf32_Ehdr *h){
    fseek(out,0,SEEK_SET);
    Elf32_Ehdr tmp = *h;
    tmp.e_type = reverse_2(tmp.e_type);
    tmp.e_machine = reverse_2(tmp.e_machine);
    tmp.e_version = reverse_4(tmp.e_version);
    tmp.e_entry = reverse_4(tmp.e_entry);
    tmp.e_phoff = reverse_4(tmp.e_phoff);
    tmp.e_shoff = reverse_4(tmp.e_shoff);
    tmp.e_flags = reverse_4(tmp.e_flags);
    tmp.e_ehsize = reverse_2(tmp.e_ehsize);
    tmp.e_shentsize = reverse_2(tmp.e_shentsize);
    tmp.e_phentsize = reverse_2(tmp.e_phentsize);
    tmp.e_phnum = reverse_2(tmp.e_phnum);
    tmp.e_shnum = reverse_2(tmp.e_shnum);
    tmp.e_shstrndx = reverse_2(tmp.e_shstrndx);
    fwrite(&tmp,0x34,1,out);
}

void w_SectionTable(FILE *out, Elf32_Shdr *s, Elf32_Ehdr h)
{
    for (int i = 0; i < h.e_shnum; i++)
    {
        Elf32_Shdr tmp = s[i];
        /* place curseur */
       fseek(out, h.e_shoff + i * sizeof(Elf32_Shdr), SEEK_SET);

        tmp.sh_name      = reverse_4(tmp.sh_name);
        tmp.sh_type      = reverse_4(tmp.sh_type);
        tmp.sh_flags     = reverse_4(tmp.sh_flags);
        tmp.sh_addr      = reverse_4(tmp.sh_addr);
        tmp.sh_offset    = reverse_4(tmp.sh_offset);
        tmp.sh_size      = reverse_4(tmp.sh_size);
        tmp.sh_link      = reverse_4(tmp.sh_link);
        tmp.sh_info      = reverse_4(tmp.sh_info);
        tmp.sh_addralign = reverse_4(tmp.sh_addralign);
        tmp.sh_entsize   = reverse_4(tmp.sh_entsize);
        fwrite(&tmp, sizeof(Elf32_Shdr), 1, out);
    }
}


void w_SymbolTable(FILE *out, Elf32_Sym *symtab, Elf32_Shdr symhdr)
{
    fseek(out, symhdr.sh_offset, SEEK_SET);
    int nbsym = symhdr.sh_size / symhdr.sh_entsize;

    for (int i = 0; i < nbsym; i++)
    {
        Elf32_Sym tmp = symtab[i];

        tmp.st_name  = reverse_4(tmp.st_name);
        tmp.st_value = reverse_4(tmp.st_value);
        tmp.st_size  = reverse_4(tmp.st_size);
        tmp.st_shndx = reverse_2(tmp.st_shndx);
        fwrite(&tmp, sizeof(Elf32_Sym), 1, out);
    }
}

void w_RelocationTables(FILE *out, RelGroup *rel_groups, int nb_rel_groups, Elf32_Shdr *out_sh, Elf32_Ehdr out_h){
    for(int i = 0; i < nb_rel_groups; i++){
        fseek(out, out_sh[rel_groups[i].id_section].sh_offset, SEEK_SET);
        for(int j = 0; j < rel_groups[i].nb_rel; j++){
            Elf32_Rel tmp = rel_groups[i].rel[j];
            tmp.r_offset = reverse_4(tmp.r_offset);
            tmp.r_info   = reverse_4(tmp.r_info);
            fwrite(&tmp, sizeof(Elf32_Rel), 1, out);
        }
    }
}