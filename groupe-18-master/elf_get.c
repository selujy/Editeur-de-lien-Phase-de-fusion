#include "elf_get.h"

size_t fread_bigTOlittl(void *buffer, size_t blocSize, size_t blocCount, FILE *stream)
{
    size_t res = fread(buffer, blocSize, blocCount, stream);
    if (blocSize == 2)
    {
        uint16_t *tmp16 = buffer;
        *tmp16 = reverse_2((*tmp16));
        buffer = tmp16;
    }
    else
    {
        uint32_t *tmp32 = buffer;
        *tmp32 = reverse_4((*tmp32));
        buffer = tmp32;
    }
    return res;
}

readBeOrLe choose_fread()
{
    if (is_big_endian())
        return &fread;
    else
        return &fread_bigTOlittl;
}

void free_elf_rel(RelGroup *rel_group,int nb_rel_group){
    if(!rel_group) return;
    for(int i=0;i<nb_rel_group;i++){
        if(rel_group[i].rel){
            free(rel_group[i].rel);
        }
    }
    free(rel_group);
}

// Le fichier est supposé deja ouvert
void set_sectionTable(FILE *f, Elf32_Shdr **elf_sh, Elf32_Ehdr *elf_h)
{
    if (fseek(f, elf_h->e_shoff, SEEK_SET))
    {
        fprintf(stderr, "Erreur lors de la modification du pointeur du fichier.\n");
        return;
    }

    int nb_section = elf_h->e_shnum;

    // on alloue l'espace necessaire à la section table
    *elf_sh = malloc(sizeof(Elf32_Shdr) * nb_section);
    if (!*elf_sh)
    {
        fprintf(stderr, "Erreur lors de l'allocation de elf_sh.");
        return;
    }

    // on lit tous les sh_name pour remplir temporairement elf_sh
    readBeOrLe read = choose_fread();
    for (int i = 0; i < nb_section; i++)
    {
        read(&(*elf_sh)[i].sh_name, 4, 1, f);
        read(&(*elf_sh)[i].sh_type, 4, 1, f);
        read(&(*elf_sh)[i].sh_flags, 4, 1, f);
        read(&(*elf_sh)[i].sh_addr, 4, 1, f);
        read(&(*elf_sh)[i].sh_offset, 4, 1, f);
        read(&(*elf_sh)[i].sh_size, 4, 1, f);
        read(&(*elf_sh)[i].sh_link, 4, 1, f);
        read(&(*elf_sh)[i].sh_info, 4, 1, f);
        read(&(*elf_sh)[i].sh_addralign, 4, 1, f);
        read(&(*elf_sh)[i].sh_entsize, 4, 1, f);
    }
    return;
}

void set_elfHeader(FILE *f, Elf32_Ehdr *elf_h)
{
    rewind(f);
    fread(&elf_h->e_ident, 16, 1, f);

    readBeOrLe read = choose_fread();
    read(&elf_h->e_type, 2, 1, f);
    read(&elf_h->e_machine, 2, 1, f);
    read(&elf_h->e_version, 4, 1, f);
    read(&elf_h->e_entry, 4, 1, f);
    read(&elf_h->e_phoff, 4, 1, f);
    read(&elf_h->e_shoff, 4, 1, f);
    read(&elf_h->e_flags, 4, 1, f);
    read(&elf_h->e_ehsize, 2, 1, f);
    read(&elf_h->e_phentsize, 2, 1, f);
    read(&elf_h->e_phnum, 2, 1, f);
    read(&elf_h->e_shentsize, 2, 1, f);
    read(&elf_h->e_shnum, 2, 1, f);
    read(&elf_h->e_shstrndx, 2, 1, f);

    if (ferror(f))
        elf_h = NULL;
    return;
}

void set_elfSym(FILE *f, Elf32_Shdr *elf_sh, Elf32_Ehdr elf_h, Elf32_Sym **elf_st)
{

    int ind = ind_Section(f, elf_h, elf_sh, ".symtab");
    if (ind == -1)
    {
        fprintf(stderr, "Index error");
        return;
    }
    int taille = elf_sh[ind].sh_size / elf_sh[ind].sh_entsize;
    *elf_st = malloc(sizeof(Elf32_Sym) * (taille));
    
    // On se place au debut de la section .symtab
    fseek(f, elf_sh[ind].sh_offset, SEEK_SET);
    readBeOrLe read = choose_fread();
    for (int i = 0; i < taille; i++)
    {
        if (f == NULL || elf_st == NULL)
        {
            return;
        }
        read(&(*elf_st)[i].st_name, 4, 1, f);
        read(&(*elf_st)[i].st_value, 4, 1, f);
        read(&(*elf_st)[i].st_size, 4, 1, f);
        fread(&(*elf_st)[i].st_info, 1, 1, f);
        fread(&(*elf_st)[i].st_other, 1, 1, f);
        read(&(*elf_st)[i].st_shndx, 2, 1, f); // test de robusteste à faire
    }
}
void set_elfRel(FILE *f, Elf32_Shdr *elf_sh, Elf32_Ehdr elf_h, RelGroup **rel_group, int *nb_rel_group)
{
    readBeOrLe read = choose_fread();

    *rel_group = NULL;
    int id_section_rel = 0;
    int nb_section = elf_h.e_shnum;
    for(int i=0;i<nb_section;i++){
        if(elf_sh[i].sh_type == SHT_REL){
            (*rel_group) = realloc((*rel_group), sizeof(RelGroup) * (id_section_rel+1));
            if (!(*rel_group))
            {
                fprintf(stderr, "Erreur lors de la réallocation de REL.");
                return;
            }
            (*rel_group)[id_section_rel].nb_rel = elf_sh[i].sh_size / sizeof(Elf32_Rel);
            (*rel_group)[id_section_rel].rel = malloc(sizeof(Elf32_Rel) * (*rel_group)[id_section_rel].nb_rel);
            if (!(*rel_group)[id_section_rel].rel)
            {
                free_elf_rel(*rel_group,id_section_rel+1);
                fprintf(stderr, "Erreur lors de l'allocation de REL.");
                return;
            }
            (*rel_group)[id_section_rel].id_section = i;
            for(int k=0;k<(*rel_group)[id_section_rel].nb_rel;k++){
                fseek(f, elf_sh[i].sh_offset + k * sizeof(Elf32_Rel), SEEK_SET);
                read(&(*rel_group)[id_section_rel].rel[k].r_offset, 4, 1, f);
                read(&(*rel_group)[id_section_rel].rel[k].r_info, 4, 1, f);
            }
            id_section_rel++;
        }
    }
    *nb_rel_group = id_section_rel;
}


