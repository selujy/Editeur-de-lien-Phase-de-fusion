#include "fusion.h"

/*Ceci nous sert à stocker les offset des noms de symtab (NameSection_Off[0]) et strtab (NameSection_Off[1])*/
Elf32_Shdr NameSection_Off[2];

int detect_SameSectionType(const char *name, uint32_t type, FILE *f1, Elf32_Shdr *s1, Elf32_Ehdr h1)
{
    int sectionNb1 = h1.e_shnum;
    int ind = -1;
    char str1[50];
    for (int i = 0; i < sectionNb1; i++)
    {
        sectionNameToString(f1, str1, s1, h1, i);
        if (s1[i].sh_type == type && strcmp(str1, name) == 0)
        {
            ind = i;
        }
    }
    return ind;
}

void concat(FILE *out, uint32_t out_off, FILE *obj1, uint32_t obj1_off, size_t S_size1, FILE *obj2, uint32_t obj2_off, size_t S_size2)
{
    fseek(out, out_off, SEEK_SET);
    fseek(obj1, obj1_off, SEEK_SET);
    fseek(obj2, obj2_off, SEEK_SET);
    uint8_t *section;

    if (S_size1 != 0)
        section = malloc(S_size1);
    else if (S_size2 != 0)
        section = malloc(S_size2);
    else
        return;

    if (!section)
        return;
    fread(section, S_size1, 1, obj1);
    fwrite(section, S_size1, 1, out);

    if (S_size1 < S_size2 && S_size1 != 0)
        section = realloc(section, S_size2);

    if (!section)
        return;
    fread(section, S_size2, 1, obj2);
    fwrite(section, S_size2, 1, out);

    free(section);
}

new_num *init_list(int nbElem)
{
    new_num *l = malloc(sizeof(new_num) * (nbElem + 1));
    for (int i = 0; i <= nbElem; i++)
    {
        l[i] = (new_num){-1, -1, -1};
    }
    return l;
}

void append_NewNum(new_num *l, int *len, int ind_b4, int ind_aftr, int size_b4)
{
    l[*len].ind_b4 = ind_b4;
    l[*len].ind_aftr = ind_aftr;
    l[*len].size_b4 = size_b4;
    (*len)++;
}

// Return the lenght of shstrtab
int construct_str(char *str, char *section_str, int len_sh)
{
    int len = strlen(section_str);
    for (int i = 0; i <= len; i++)
    {
        str[len_sh + i] = section_str[i];
    }
    return len + 1;
}

// shstrtab est construit de toute pieces. mais on pourrait : (voir ci dessous)
/*shstrtab pourrait etre une copie des donnees de la section shstrtab de s1*/
new_num *fusion_Section(FILE *out, Elf32_Shdr *out_sh, int *len_out_sh, char *str_shstrtab, FILE *obj1, Elf32_Shdr *s1, Elf32_Ehdr h1, FILE *obj2, Elf32_Shdr *s2, Elf32_Ehdr h2)
{
    int maxSection = h1.e_shnum + h2.e_shnum;
    new_num *list = init_list(maxSection);
    out_sh[0] = s1[0]; // on recopie NULL qui est toujour à l'indice 0;
    int z = 0;
    uint32_t offset = s1[1].sh_offset;
    int i = 1;
    int ind;
    int len_shstrtab = 1;
    str_shstrtab[0] = 0;
    Elf32_Shdr shstrtab;
    char str[50];
    while (i < h1.e_shnum)
    {
        sectionNameToString(obj1, str, s1, h1, i);
        ind = detect_SameSectionType(str, s1[i].sh_type, obj2, s2, h2);
        if (strcmp(str, ".shstrtab") == 0)
        {
            shstrtab = s1[i];
            shstrtab.sh_name = len_shstrtab;
        }
        if (s1[i].sh_type != SHT_SYMTAB && s1[i].sh_type != SHT_STRTAB)
        {
            out_sh[*len_out_sh] = s1[i];
            out_sh[*len_out_sh].sh_offset = offset;
            out_sh[*len_out_sh].sh_name = len_shstrtab;
            if (ind != -1 && s1[i].sh_type != SHT_ARM_ATTRIBUTES)
            {
                concat(out, offset, obj1, s1[i].sh_offset, s1[i].sh_size, obj2, s2[ind].sh_offset, s2[ind].sh_size);
                append_NewNum(list, &z, ind, i, s1[i].sh_size);
                out_sh[*len_out_sh].sh_size = s1[i].sh_size + s2[ind].sh_size;
                offset += s1[i].sh_size + s2[ind].sh_size;
            }
            else
            {
                concat(out, offset, obj1, s1[i].sh_offset, s1[i].sh_size, obj2, 0, 0);
                offset += s1[i].sh_size;
            }
            (*len_out_sh)++;
        }
        else if (strcmp(str, ".symtab") == 0)
        {
            NameSection_Off[0] = s1[i];
            NameSection_Off[0].sh_name = len_shstrtab;
        }
        else if (strcmp(str, ".strtab") == 0)
        {
            NameSection_Off[1] = s1[i];
            NameSection_Off[1].sh_name = len_shstrtab;
        }
        len_shstrtab += construct_str(str_shstrtab, str, len_shstrtab);
        i++;
    }
    i = 1;
    while (i < h2.e_shnum)
    {
        sectionNameToString(obj2, str, s2, h2, i);
        ind = detect_SameSectionType(str, s2[i].sh_type, obj1, s1, h1);
        if (ind == -1)
        {
            concat(out, offset, obj2, s2[i].sh_offset, s2[i].sh_size, obj1, 0, 0);
            append_NewNum(list, &z, i, *len_out_sh, s2[i].sh_size);
            out_sh[*len_out_sh] = s2[i];
            out_sh[*len_out_sh].sh_offset = offset;
            out_sh[*len_out_sh].sh_name = len_shstrtab;
            offset += s2[i].sh_size;
            len_shstrtab += construct_str(str_shstrtab, str, len_shstrtab);
            (*len_out_sh)++;
        }
        i++;
    }
    /*Adding shstratab section to section header "out_sh"*/
    out_sh[*len_out_sh] = shstrtab;
    out_sh[*len_out_sh].sh_offset = offset;
    out_sh[*len_out_sh].sh_size = len_shstrtab;
    (*len_out_sh)++;
    return list;
}

int detect_SameSymbolBind(const char *name, uint32_t bind, FILE *f1, Elf32_Shdr *sh1, Elf32_Sym *sy1, Elf32_Ehdr h1, int symbolNb)
{
    int ind = -1;
    char str1[50];
    for (int i = 0; i < symbolNb; i++)
    {
        if (ELF32_ST_TYPE(sy1[i].st_info) == STT_SECTION)
            sectionNameToString(f1, str1, sh1, h1, sy1[i].st_shndx);
        else
            symbolNameToString(f1, str1, sh1, h1, sy1, sy1[i].st_name);

        if (ELF32_ST_BIND(sy1[i].st_info) == bind && strcmp(str1, name) == 0)
        {
            ind = i;
        }
    }
    return ind;
}

/*Copy n symbols from symtab to out*/
void cpy_Symb(Elf32_Sym *out, Elf32_Sym *symtab, int n)
{
    int ind = 0;
    for (int i = 0; i < n; i++)
    {
        out[i] = symtab[i];
    }
}

/*Return the index of l when "one element" of l match ind and id_file (0 for the first file / 1 for the second), else return -1*/
int find_ind(new_num *l, int ind)
{
    int i = 0;
    while (l[i].ind_b4 != -1)
    {
        if (l[i].ind_b4 == ind)
            return i;
        i++;
    }
    return -1;
}

void append(int *l,int *i,int e){l[*i] = e; (*i)++;}

//Construire .strtab pendant la fusion
//strtab est une copy des donnees de strtab du fichier obj1
new_num *fusion_Symboltable(Elf32_Sym *out_sy,Elf32_Shdr *out_sh,int *len_out_sh,char *strtab,int *len_strtab,new_num *NUMSection,FILE *obj1,Elf32_Shdr *sh1,Elf32_Sym *sy1,int NbSymbol1,Elf32_Ehdr h1,FILE *obj2,Elf32_Shdr *sh2,Elf32_Sym *sy2,int maxSymbol_obj2,Elf32_Ehdr h2){
    new_num *list = init_list(maxSymbol_obj2);
    
    /*Copy all symbol from "sy1" to "out"*/
    cpy_Symb(out_sy,sy1,NbSymbol1);
    char str[50];

    /*Completing "out_sy" with symbols from s2*/
    int ind;
    int j = NbSymbol1;
    int LISTind[NbSymbol1];
    int len = 0;
    int i = 1;
    int a = 0;
    uint32_t tmp_name;
    while(i<maxSymbol_obj2){
        symbolNameToString(obj2,str,sh2,h2,sy2,sy2[i].st_name);
        if(ELF32_ST_BIND(sy2[i].st_info) == STB_GLOBAL){
            ind = detect_SameSymbolBind(str,STB_GLOBAL,obj1,sh1,sy1,h1,NbSymbol1);
            if(ind != -1){
                if (sy1[ind].st_shndx == STN_UNDEF && sy2[i].st_shndx != STN_UNDEF)
                {
                    tmp_name = out_sy[ind].st_name;
                    out_sy[ind] = sy2[i]; // on remplace par la définition de sy2
                    out_sy[ind].st_name = tmp_name;
                    append(LISTind,&len,ind);
                    append_NewNum(list, &a, i, ind, -1);  // on note le changement
                }else if(sy1[ind].st_shndx != STN_UNDEF && sy2[i].st_shndx == STN_UNDEF){
                    append_NewNum(list, &a, i, ind, -1);
                
                }else if(ind != i && sy1[ind].st_shndx == STN_UNDEF && sy2[i].st_shndx == STN_UNDEF){
                    append_NewNum(list, &a, i, ind, -1);
                }
                else if (sy1[ind].st_shndx != STN_UNDEF && sy2[i].st_shndx != STN_UNDEF)
                {
                    fprintf(stderr, "Error linking : Multi definition for %s\n", str);
                    exit(1);
                }
            }
            else{
                out_sy[j] = sy2[i];
                out_sy[j].st_name = *(len_strtab);
                *(len_strtab) += construct_str(strtab,str,*(len_strtab));
                append_NewNum(list,&a,i,j,-1);
                append(LISTind,&len,j);
                j++;
            }
        }
        else{
            uint32_t type = ELF32_ST_TYPE(sy2[i].st_info);
            if(type == STT_SECTION){
                sectionNameToString(obj2,str,sh2,h2,sy2[i].st_shndx);
            }
            ind = detect_SameSymbolBind(str,STB_LOCAL,obj1,sh1,sy1,h1,NbSymbol1);
            if(type != STT_SECTION || ind == -1){
                out_sy[j] = sy2[i];
                if(type != STT_SECTION && ind == -1){
                    out_sy[j].st_name = *(len_strtab);
                    *(len_strtab) += construct_str(strtab,str,*(len_strtab));
                }
                else{out_sy[j].st_name = sy1[ind].st_name;}
                append_NewNum(list,&a,i,j,-1);
                append(LISTind,&len,j);
                j++;
            }
        }
        i++;
    }

    /*Correcting Ndx and Value*/
    for(int z = 0; z<len;z++){
        i = LISTind[z];
        ind = find_ind(NUMSection,out_sy[i].st_shndx);
        if(ind != -1){    
            if(NUMSection[ind].ind_b4 != NUMSection[ind].ind_aftr)
                out_sy[i].st_shndx = NUMSection[ind].ind_aftr;
            else
                out_sy[i].st_value += NUMSection[ind].size_b4;
        }
    }

    /*completing section header with strtab and symtab*/
    int size;
    for(int a = 0; a<2;a++){
        if(a == 0) size = j * 0x10;
        else size = *(len_strtab);
        out_sh[*(len_out_sh)] = NameSection_Off[a];
        out_sh[*(len_out_sh)].sh_offset = out_sh[*(len_out_sh) - 1].sh_offset + out_sh[*(len_out_sh) - 1].sh_size;
        out_sh[*(len_out_sh)].sh_size = size;
        (*len_out_sh)++;
    }

    return list;
}

void add_rel(Elf32_Rel *target, RelGroup add_rel, uint32_t delta_sec, new_num *NUMSymbol)
{

    for (int j = 0; j < add_rel.nb_rel; j++)
    {
        uint32_t sym_index = ELF32_R_SYM(add_rel.rel[j].r_info);
        target[j].r_offset = add_rel.rel[j].r_offset + delta_sec;
        int ind = find_ind(NUMSymbol, sym_index);
        uint32_t new_sym;
        if (ind == -1) {
            new_sym = sym_index;
        } else {
            new_sym = NUMSymbol[ind].ind_aftr;
        }

        uint32_t type = ELF32_R_TYPE(add_rel.rel[j].r_info);
        target[j].r_info = ELF32_R_INFO(new_sym, type);
    }
}

void cpy_rel(Elf32_Rel *target, RelGroup cpy){
    for (int j = 0; j < cpy.nb_rel; j++){
        target[j].r_offset = cpy.rel[j].r_offset;
        target[j].r_info = cpy.rel[j].r_info;
    }
}

int in_RelGroup(RelGroup *rel_group, int nb_rel_group, RelGroup rel2, FILE *f1, FILE *f2, Elf32_Ehdr h1, Elf32_Ehdr h2, Elf32_Shdr *sh1, Elf32_Shdr *sh2)
{
    char *name2 = malloc(sh2[h2.e_shstrndx].sh_size * sizeof(char));
    char *name1 = malloc(sh1[h1.e_shstrndx].sh_size * sizeof(char));
    sectionNameToString(f2, name2, sh2, h2, rel2.id_section);
    for (int i = 0; i < nb_rel_group; i++)
    {
        sectionNameToString(f1, name1, sh1, h1, rel_group[i].id_section);
        if (strcmp(name1, name2) == 0)
        {
            free(name1);
            free(name2);
            return i;
        }
    }
    free(name1);
    free(name2);
    return -1;
}

void fusion_RelocationTables(RelGroup **out_rel, int *nb_rel_group_out, FILE *f1, Elf32_Ehdr h1, RelGroup *rel1, int nb_rel_group1, Elf32_Shdr *sh1, FILE *f2, Elf32_Ehdr h2, RelGroup *rel2, int nb_rel_group2, Elf32_Shdr *sh2, new_num *NUMSection, new_num *NUMSymbol)
{

    uint32_t delta_sec = 0;
    *out_rel = calloc(nb_rel_group1 + nb_rel_group2, sizeof(RelGroup));
    if (!(*out_rel))
    {
        fprintf(stderr, "Erreur lors de l'allocation de REL fusionné.");
        return;
    }
    for (int i = 0; i < nb_rel_group1; i++)
    {
        (*out_rel)[i].rel = malloc(sizeof(Elf32_Rel) * rel1[i].nb_rel);
        if (!(*out_rel)[i].rel)
        {
            fprintf(stderr, "Erreur lors de l'allocation de REL fusionné.");
            free_elf_rel(*out_rel, i + 1);
            return;
        }
        int ind = find_ind(NUMSection, rel1[i].id_section);
        if (ind == -1)
        {
            fprintf(stderr, "Erreur lors de la fusion des tables de relocation : section introuvable.\n");
            free_elf_rel(*out_rel, i + 1);
            return;
        }
        (*out_rel)[i].id_section = NUMSection[ind].ind_aftr;
        cpy_rel((*out_rel)[i].rel, rel1[i]);
        (*out_rel)[i].nb_rel = rel1[i].nb_rel;
        *nb_rel_group_out = *nb_rel_group_out + 1;
    }
    for (int j = 0; j < nb_rel_group2; j++)
    {

        int index = in_RelGroup((*out_rel), *nb_rel_group_out, rel2[j], f1, f2, h1, h2, sh1, sh2);
        if (index != -1)
        {
            int old_nb = (*out_rel)[index].nb_rel;
            int total_rel = old_nb + rel2[j].nb_rel;

            (*out_rel)[index].rel = realloc((*out_rel)[index].rel, sizeof(Elf32_Rel) * total_rel);
            uint32_t section_delta = sh1[rel1[index].id_section].sh_size;
            add_rel((*out_rel)[index].rel + old_nb,rel2[j],section_delta,NUMSymbol);

            (*out_rel)[index].nb_rel = total_rel;
        }
        else
        {
            index = *nb_rel_group_out;
            delta_sec = 0;
            (*out_rel)[index].rel = malloc(sizeof(Elf32_Rel) * rel2[j].nb_rel);
            if (!(*out_rel)[index].rel)
            {
                fprintf(stderr, "Erreur lors de l'allocation de REL fusionné.");
                free_elf_rel(*out_rel, index + 1);
                return;
            }
            int ind = find_ind(NUMSection, rel2[j].id_section);
            if (ind == -1)
            {
                fprintf(stderr, "Erreur lors de la fusion des tables de relocation : section introuvable.\n");
                free_elf_rel(*out_rel, index + 1);
                return;
            }
            (*out_rel)[index].id_section = NUMSection[ind].ind_aftr;
            add_rel((*out_rel)[index].rel, rel2[j], delta_sec, NUMSymbol);
            (*out_rel)[index].nb_rel = rel2[j].nb_rel;
            *nb_rel_group_out = *nb_rel_group_out + 1;
        }
    }
}
