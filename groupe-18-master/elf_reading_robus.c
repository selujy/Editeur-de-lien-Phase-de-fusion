#include "elf_reading.h"

int is_ELF(FILE *f)
{
    unsigned char magic[4];

    if (f == NULL)
    {
        printf("Fichier invalide\n");
        return 0;
    }
    fseek(f, 0, SEEK_SET); // debut du ficchier

    /* Lire les 4 premiers octets */
    if (fread(magic, 1, 4, f) != 4)
    {
        printf("Erreur de lecture\n");
        return 0;
    }
    /* Vérif des 4 octets 0x7f E L F*/
    if (magic[0] == 0x7f &&
        magic[1] == 'E' &&
        magic[2] == 'L' &&
        magic[3] == 'F')
    {
        // printf("est un ELF\n");
        return 1;
    }
    else
    {
        // printf("pas un ELF\n");
        return 0;
    }
}

void p_header(Elf32_Ehdr elf_h)
{
    const char *class = eiClassToString(elf_h.e_ident[EI_CLASS]);
    const char *data = eiDataToString(elf_h.e_ident[EI_DATA]);
    const char *version = eiVersionToString(elf_h.e_ident[EI_VERSION]);
    const char *type = elfTypeToString(elf_h.e_type);
    const char *machine = elfMachineToString(elf_h.e_machine);
    const char *osabi = eiOSABIToString(elf_h.e_ident[EI_OSABI]);

    printf("ELF Header:\n");
    printf("  Magic:   ");
    for (size_t i = 0; i < EI_NIDENT; i++)
    {
        printf("%02x", elf_h.e_ident[i]);
        if (i != EI_NIDENT - 1)
        {
            printf(" ");
        }
    }
    printf("\n");

    printf("  %-41s %s\n", "Class:", class);
    printf("  %-41s %s\n", "Data:", data); // on part du principe que c'est en big endian, à vérifier si besoin
    printf("  %-41s %s\n", "Version:", version);
    printf("  %-41s %s\n", "OS/ABI:", osabi);
    printf("  %-41s %d\n", "ABI Version:", elf_h.e_ident[EI_ABIVERSION]);
    printf("  %-41s %s\n", "Type:", type);
    printf("  %-41s %s\n", "Machine:", machine);
    printf("  %-41s 0x%x\n", "Version:", elf_h.e_version);
    printf("  %-41s 0x%x\n", "Entry point address:", elf_h.e_entry);
    printf("  %-41s %d (bytes into file)\n", "Start of program headers:", elf_h.e_phoff);
    printf("  %-41s %d (bytes into file)\n", "Start of section headers:", elf_h.e_shoff);
    printf("  %-41s 0x%x, %s\n", "Flags:", elf_h.e_flags, "Version5 EABI");
    printf("  %-41s %d (bytes)\n", "Size of this header:", elf_h.e_ehsize);
    printf("  %-41s %d (bytes)\n", "Size of program headers:", elf_h.e_phentsize);
    printf("  %-41s %d\n", "Number of program headers:", elf_h.e_phnum);
    printf("  %-41s %d (bytes)\n", "Size of section headers:", elf_h.e_shentsize);
    printf("  %-41s %d\n", "Number of section headers:", elf_h.e_shnum);
    printf("  %-41s %d\n", "Section header string table index:", elf_h.e_shstrndx);
}

void p_SectionTable(FILE *f, Elf32_Shdr *elf_sh, Elf32_Ehdr elf_h)
{
    char *str = calloc(1, 255 * sizeof(char));
    printf("There are %d section headers, starting at offset 0x%02x:\n\n", elf_h.e_shnum, elf_h.e_shoff);
    printf("Section Headers:\n");

    printf("  [Nr] Name              Type            Addr     Off    Size   ES Flg Lk Inf Al\n");
    for (int i = 0; i < elf_h.e_shnum; i++)
    {
        sectionNameToString(f, str, elf_sh, elf_h, i);
        printf("  [%2d] %-17s %-15s %08x %06x %06x %02x %3s %2d %3d %2d\n",
               i,
               str,
               sectionTypeToString(elf_sh[i].sh_type),
               elf_sh[i].sh_addr,
               elf_sh[i].sh_offset,
               elf_sh[i].sh_size,
               elf_sh[i].sh_entsize,
               sectionFlagsToString(elf_sh[i].sh_flags),
               elf_sh[i].sh_link,
               elf_sh[i].sh_info,
               elf_sh[i].sh_addralign);
    }
    /*Flags definition*/
    printf("Key to Flags:\n"
           "  W (write), A (alloc), X (execute), M (merge), S (strings), I (info),\n"
           "  L (link order), O (extra OS processing required), G (group), T (TLS),\n"
           "  C (compressed), x (unknown), o (OS specific), E (exclude),\n"
           "  D (mbind), y (purecode), p (processor specific)\n");
    free(str);
}

void p_SymbolTable(FILE *f, Elf32_Shdr *elf_sh, Elf32_Ehdr elf_h, Elf32_Sym *elf_st)
{
    char *sec_name = calloc(1, 255 * sizeof(char));
    printf("\n");

    int ind = ind_Section(f, elf_h, elf_sh, ".symtab");
    if (ind == -1)
    {
        fprintf(stderr, " p_SymbolTable : section .symtab manquant\n");
    }
    if (elf_sh[ind].sh_entsize == 0 && elf_sh[ind].sh_size != 0)
    {
        // doit afficher une érreur car il ne peut pas avoir une section symtab non vide de taille 0
        fprintf(stderr, " p_SymbolTable: section non vide de taille 0\n");
    }
    if (elf_sh[ind].sh_size % elf_sh[ind].sh_entsize != 0)
    {
        // problème de répartition de l'espace
        fprintf(stderr, " p_SymbolTable: existe des symboles avec des octets en trop ou en moins + vérifier si symtab vide\n");
    }

    int taille = elf_sh[ind].sh_size / elf_sh[ind].sh_entsize;
    printf("Symbol table '.symtab' contains %d entries:\n", taille);

    int type;

    printf("  %5s %8s  %4s %-7s %-6s %-8s %-3s %-17s\n",
           "Num:", "Value", "Size", "Type", "Bind", "Vis", "Ndx", "Name");
    for (int i = 0; i < taille; i++)
    {
        type = ELF32_ST_TYPE(elf_st[i].st_info);
        if (type == STT_SECTION)
        {
            sectionNameToString(f, sec_name, elf_sh, elf_h, elf_st[i].st_shndx);
        }
        else
        {
            symbolNameToString(f, sec_name, elf_sh, elf_h, elf_st, elf_st[i].st_name);
        }
        printf("  %4d: %08x  %4d %-7s %-6s %-7s %4s %-17s \n",
               i,
               elf_st[i].st_value,
               elf_st[i].st_size,
               symboleTypeToString(type),
               symboleBindToString(ELF32_ST_BIND(elf_st[i].st_info)),
               symboleVisToString(elf_st[i].st_other),
               symboleNdxToString(elf_st[i].st_shndx),
               sec_name);
    }
    free(sec_name);
}

void p_Section(FILE *f, Elf32_Shdr *elf_sh, Elf32_Ehdr elf_h, int num)
{
    if (num < 0 || num >= elf_h.e_shnum)
        return;

    Elf32_Shdr elf_sec = elf_sh[num];

    char *sec_name = calloc(1, 255 * sizeof(char));
    sectionNameToString(f, sec_name, elf_sh, elf_h, num);

    if (elf_sec.sh_size == 0 || elf_sec.sh_type == SHT_NULL)
    {
        printf("Section '%s' has no data to dump.\n",
               sec_name ? sec_name : "");
        free(sec_name);
        return;
    }

    printf("\n");
    printf("Hex dump of section '%s':\n", sec_name);

    for (int i = 0; i < elf_h.e_shnum; i++)
    {
        if (elf_sh[i].sh_info == num && (elf_sh[i].sh_type == SHT_RELA || elf_sh[i].sh_type == SHT_REL))
        {
            printf(" NOTE: This section has relocations against it, but these have NOT been applied to this dump.\n");
            break;
        }
    }

    unsigned char *data = malloc(elf_sec.sh_size * sizeof(unsigned char));
    if (!data)
    {
        free(sec_name);
        fprintf(stderr, "Erreur allocation data\n");
        return;
    }

    fseek(f, elf_sec.sh_offset, SEEK_SET);
    fread(data, 1, elf_sec.sh_size, f);
    for (uint32_t i = 0; i < elf_sec.sh_size; i += 16)
    {
        printf("  0x%08x ", i);

        for (uint32_t j = 0; j < 16; j++)
        {
            if (i + j < elf_sec.sh_size)
                printf("%02x", data[i + j]);
            else
                printf("%2s", " ");
            if ((j + 1) % 4 == 0)
            {
                printf(" ");
            }
        }

        printf(" ");
        for (uint32_t j = 0; j < 16 && i + j < elf_sec.sh_size; j++)
        {
            unsigned char c = data[i + j];
            printf("%c", isprint(c) ? c : '.');
        }
        printf("\n");
    }
    printf("\n");

    free(data);
    free(sec_name);
}

void p_AllSections(FILE *f, Elf32_Shdr *elf_sh, Elf32_Ehdr elf_h)
{
    for (int i = 0; i < elf_h.e_shnum; i++)
    {
        p_Section(f, elf_sh, elf_h, i);
    }
}

void p_ReimplantationTable(FILE *f, Elf32_Shdr *elf_sh, Elf32_Ehdr elf_h, Elf32_Sym *elf_st, RelGroup *elf_rel, int nb_rel_group)
{
    char *name_section = malloc(255 * sizeof(char));
    if (!name_section)
    {
        fprintf(stderr, "Erreur allocation nom de section\n");
        return;
    }
    char *name_sym = malloc(255 * sizeof(char));
    if (!name_sym)
    {
        fprintf(stderr, "Erreur allocation nom de symbole\n");
        free(name_section);
        return;
    }

    for (int i = 0; i < nb_rel_group; i++)
    {
        sectionNameToString(f, name_section, elf_sh, elf_h, elf_rel[i].id_section);
        int offset_section = elf_sh[elf_rel[i].id_section].sh_offset;
        char *entry = elf_rel[i].nb_rel > 1 ? "entries" : "entry";

        printf("\n");
        printf("Relocation section '%s' at offset 0x%x contains %d %s:\n", name_section, offset_section, elf_rel[i].nb_rel, entry);
        printf(" %-11s %-7s %-16s%-11s%-10s\n", "Offset", "Info", "Type", "Sym.Value", "Sym. Name");

        for (int j = 0; j < elf_rel[i].nb_rel; j++)
        {
            uint32_t sym_id = ELF32_R_SYM(elf_rel[i].rel[j].r_info);

            int ind = ind_Section(f, elf_h, elf_sh, ".symtab");
            if (ind == -1)
            {
                fprintf(stderr, " p_ReimplantationTable : section .symtab manquant\n");
                continue;
            }
            if (elf_sh[ind].sh_entsize == 0 && elf_sh[ind].sh_size != 0)
            {
                // doit afficher une érreur car il ne peut pas avoir une section symtab non vide de taille 0
                fprintf(stderr, " p_ReimplantationTable : section non vide de taille 0\n");
                continue;
            }
            if (elf_sh[ind].sh_size % elf_sh[ind].sh_entsize != 0)
            {
                // problème de répartition de l'espace
                fprintf(stderr, " p_ReimplantationTable : existe des symboles avec des octets en trop ou en moins + vérifier si symtab vide\n");
                continue;
            }
            if (sym_id >= elf_sh[ind].sh_size / elf_sh[ind].sh_entsize)
            {
                // erreur également car l'indicce du symbole dépasse le nombre total de symbole
                fprintf(stderr, " p_ReimplantationTable : indice de symbole dépassant le nombre de symbole total\n");
                continue;
            }

            uint32_t sym_value = elf_st[sym_id].st_value;

            if (elf_st[sym_id].st_name != 0)
            {
                symbolNameToString(f, name_sym, elf_sh, elf_h, elf_st, elf_st[sym_id].st_name);
            }
            else
            {
                sectionNameToString(f, name_sym, elf_sh, elf_h, elf_st[sym_id].st_shndx);
            }

            const char *type_sym = relocTypeToString(ELF32_R_TYPE(elf_rel[i].rel[j].r_info));
            printf("%08x  %08x %-18s %08x   %-10s \n",
                   elf_rel[i].rel[j].r_offset, elf_rel[i].rel[j].r_info, type_sym, sym_value, name_sym);
        }
    }

    free(name_section);
    free(name_sym);
}