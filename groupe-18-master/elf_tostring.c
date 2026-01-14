#include "elf_tostring.h"

// ###################################################################################################
// ######################################## ELF Header Functions #####################################
// ###################################################################################################

const char *eiDataToString(uint8_t t)
{
    switch (t)
    {
    case ELFDATANONE:
        return "Invalid data encoding";
    case ELFDATA2LSB:
        return "2's complement, little endian";
    case ELFDATA2MSB:
        return "2's complement, big endian";
    default:
        return "Unknown data encoding";
    }
}

const char *eiClassToString(uint8_t t)
{
    switch (t)
    {
    case ELFCLASSNONE:
        return "Invalid class";
    case ELFCLASS32:
        return "ELF32";
    case ELFCLASS64:
        return "ELF64";
    default:
        return "Unknown class";
    }
}

const char *eiVersionToString(uint8_t t)
{
    switch (t)
    {
    case EV_NONE:
        return "0 (invalid)";
    case EV_CURRENT:
        return "1 (current)";
    }
}

const char *elfTypeToString(int t)
{
    switch (t)
    {
    case ET_NONE:
        return "NONE (No file type)";
    case ET_REL:
        return "REL (Relocatable file)";
    case ET_EXEC:
        return "EXEC (Executable file)";
    case ET_DYN:
        return "DYN (Shared object file)";
    case ET_CORE:
        return "CORE (Core file)";
    default:
        if (t >= ET_LOPROC && t <= ET_HIPROC)
        {
            return "PROC (Processor-specific)";
        }
        else
        {
            return "Unknown type";
        }
    }
}

const char *elfMachineToString(int t)
{
    switch (t)
    {
    case EM_NONE:
        return "No machine";
    case EM_M32:
        return "AT&T WE 32100";
    case EM_SPARC:
        return "SUN SPARC";
    case EM_386:
        return "Intel 80386";
    case EM_68K:
        return "Motorola m68k family";
    case EM_88K:
        return "Motorola m88k family";
    case EM_IAMCU:
        return "Intel MCU";
    case EM_860:
        return "Intel 80860";
    case EM_MIPS:
        return "MIPS R3000 big-endian";
    case EM_S370:
        return "IBM System/370";
    case EM_MIPS_RS3_LE:
        return "MIPS R3000 little-endian";
    case EM_PARISC:
        return "HPPA";
    case EM_VPP500:
        return "Fujitsu VPP500";
    case EM_SPARC32PLUS:
        return "Sun v8plus";
    case EM_960:
        return "Intel 80960";
    case EM_PPC:
        return "PowerPC";
    case EM_PPC64:
        return "PowerPC 64-bit";
    case EM_S390:
        return "IBM S390";
    case EM_SPU:
        return "IBM SPU/SPC";
    case EM_V800:
        return "NEC V800 series";
    case EM_FR20:
        return "Fujitsu FR20";
    case EM_RH32:
        return "TRW RH-32";
    case EM_RCE:
        return "Motorola RCE";
    case EM_ARM:
        return "ARM";
    case EM_FAKE_ALPHA:
        return "Digital Alpha";
    case EM_SH:
        return "Hitachi SH";
    case EM_SPARCV9:
        return "SPARC v9 64-bit";
    case EM_TRICORE:
        return "Siemens Tricore";
    case EM_ARC:
        return "Argonaut RISC Core";
    case EM_H8_300:
        return "Hitachi H8/300";
    case EM_H8_300H:
        return "Hitachi H8/300H";
    case EM_H8S:
        return "Hitachi H8S";
    case EM_H8_500:
        return "Hitachi H8/500";
    case EM_IA_64:
        return "Intel Merced";
    case EM_MIPS_X:
        return "Stanford MIPS-X";
    case EM_COLDFIRE:
        return "Motorola Coldfire";
    case EM_68HC12:
        return "Motorola M68HC12";
    case EM_MMA:
        return "Fujitsu MMA Multimedia Accelerator";
    case EM_PCP:
        return "Siemens PCP";
    case EM_X86_64:
        return "AMD x86-64 architecture";
    case EM_NCPU:
        return "Sony nCPU embedded RISC";
    case EM_NDR1:
        return "Denso NDR1 microprocessor";
    case EM_STARCORE:
        return "Motorola Start*Core processor";
    case EM_ME16:
        return "Toyota ME16 processor";
    case EM_ST100:
        return "STMicroelectronic ST100 processor";
    case EM_TINYJ:
        return "Advanced Logic Corp. Tinyj emb.fam";
    case EM_PDSP:
        return "Sony DSP Processor";
    case EM_PDP10:
        return "Digital PDP-10";
    case EM_PDP11:
        return "Digital PDP-11";
    case EM_FX66:
        return "Siemens FX66 microcontroller";
    case EM_ST9PLUS:
        return "STMicroelectronics ST9+ 8/16 mc";
    case EM_ST7:
        return "STmicroelectronics ST7 8 bit mc";
    case EM_68HC16:
        return "Motorola MC68HC16 microcontroller";
    case EM_68HC11:
        return "Motorola MC68HC11 microcontroller";
    case EM_68HC08:
        return "Motorola MC68HC08 microcontroller";
    case EM_68HC05:
        return "Motorola MC68HC05 microcontroller";
    case EM_SVX:
        return "Silicon Graphics SVx";
    case EM_ST19:
        return "STMicroelectronics ST19 8 bit mc";
    case EM_VAX:
        return "Digital VAX";
    case EM_CRIS:
        return "Axis Communications 32-bit emb.proc";
    case EM_JAVELIN:
        return "Infineon Technologies 32-bit emb.proc";
    case EM_FIREPATH:
        return "Element 14 64-bit DSP Processor";
    case EM_ZSP:
        return "LSI Logic 16-bit DSP Processor";
    case EM_MMIX:
        return "Donald Knuth's educational 64-bit proc";
    case EM_HUANY:
        return "Harvard University machine-independent object files";
    case EM_PRISM:
        return "SiTera Prism";
    case EM_FR30:
        return "Fujitsu FR30";
    case EM_D10V:
        return "Mitsubishi D10V";
    case EM_D30V:
        return "Mitsubishi D30V";
    case EM_V850:
        return "NEC v850";
    case EM_M32R:
        return "Mitsubishi M32R";
    case EM_MN10300:
        return "Matsushita MN10300";
    case EM_MN10200:
        return "Matsushita MN10200";
    case EM_PJ:
        return "picoJava";
    case EM_VIDEOCORE:
        return "Alphamosaic VideoCore";
    case EM_TMM_GPP:
        return "Thompson Multimedia General Purpose Proc";
    case EM_NS32K:
        return "National Semi. 32000";
    case EM_TPC:
        return "Tenor Network TPC";
    case EM_SNP1K:
        return "Trebia SNP 1000";
    case EM_ST200:
        return "STMicroelectronics ST200";
    case EM_IP2K:
        return "Ubicom IP2xxx";
    case EM_MAX:
        return "MAX processor";
    case EM_CR:
        return "National Semi. CompactRISC";
    case EM_F2MC16:
        return "Fujitsu F2MC16";
    case EM_MSP430:
        return "Texas Instruments msp430";
    case EM_BLACKFIN:
        return "Analog Devices Blackfin DSP";
    case EM_SE_C33:
        return "Seiko Epson S1C33 family";
    case EM_SEP:
        return "Sharp embedded microprocessor";
    case EM_ARCA:
        return "Arca RISC";
    case EM_UNICORE:
        return "PKU-Unity & MPRC Peking Uni. mc series";
    case EM_EXCESS:
        return "eXcess configurable cpu";
    case EM_DXP:
        return "Icera Semi. Deep Execution Processor";
    case EM_ALTERA_NIOS2:
        return "Altera Nios II";
    case EM_CRX:
        return "National Semi. CompactRISC CRX";
    case EM_XGATE:
        return "Motorola XGATE";
    case EM_C166:
        return "Infineon C16x/XC16x";
    case EM_M16C:
        return "Renesas M16C";
    case EM_DSPIC30F:
        return "Microchip Technology dsPIC30F";
    case EM_CE:
        return "Freescale Communication Engine RISC";
    case EM_M32C:
        return "Renesas M32C";
    case EM_TSK3000:
        return "Altium TSK3000";
    case EM_RS08:
        return "Freescale RS08";
    case EM_SHARC:
        return "Analog Devices SHARC family";
    case EM_ECOG2:
        return "Cyan Technology eCOG2";
    case EM_SCORE7:
        return "Sunplus S+core7 RISC";
    case EM_DSP24:
        return "New Japan Radio (NJR) 24-bit DSP";
    case EM_VIDEOCORE3:
        return "Broadcom VideoCore III";
    case EM_LATTICEMICO32:
        return "RISC for Lattice FPGA";
    case EM_SE_C17:
        return "Seiko Epson C17";
    case EM_TI_C6000:
        return "Texas Instruments TMS320C6000 DSP";
    case EM_TI_C2000:
        return "Texas Instruments TMS320C2000 DSP";
    case EM_TI_C5500:
        return "Texas Instruments TMS320C55x DSP";
    case EM_TI_ARP32:
        return "Texas Instruments App. Specific RISC";
    case EM_TI_PRU:
        return "Texas Instruments Prog. Realtime Unit";
    case EM_MMDSP_PLUS:
        return "STMicroelectronics 64bit VLIW DSP";
    case EM_CYPRESS_M8C:
        return "Cypress M8C";
    case EM_R32C:
        return "Renesas R32C";
    case EM_TRIMEDIA:
        return "NXP Semi. TriMedia";
    case EM_QDSP6:
        return "QUALCOMM DSP6";
    case EM_8051:
        return "Intel 8051 and variants";
    case EM_STXP7X:
        return "STMicroelectronics STxP7x";
    case EM_NDS32:
        return "Andes Tech. compact code emb. RISC";
    case EM_ECOG1X:
        return "Cyan Technology eCOG1X";
    case EM_MAXQ30:
        return "Dallas Semi. MAXQ30 mc";
    case EM_XIMO16:
        return "New Japan Radio (NJR) 16-bit DSP";
    case EM_MANIK:
        return "M2000 Reconfigurable RISC";
    case EM_CRAYNV2:
        return "Cray NV2 vector architecture";
    case EM_RX:
        return "Renesas RX";
    case EM_METAG:
        return "Imagination Tech. META";
    case EM_MCST_ELBRUS:
        return "MCST Elbrus";
    case EM_ECOG16:
        return "Cyan Technology eCOG16";
    case EM_CR16:
        return "National Semi. CompactRISC CR16";
    case EM_ETPU:
        return "Freescale Extended Time Processing Unit";
    case EM_SLE9X:
        return "Infineon Tech. SLE9X";
    case EM_L10M:
        return "Intel L10M";
    case EM_K10M:
        return "Intel K10M";
    case EM_AARCH64:
        return "ARM AARCH64";
    case EM_AVR32:
        return "Amtel 32-bit microprocessor";
    case EM_STM8:
        return "STMicroelectronics STM8";
    case EM_TILE64:
        return "Tilera TILE64";
    case EM_TILEPRO:
        return "Tilera TILEPro";
    case EM_TILEGX:
        return "Tilera TILE-Gx";
    case EM_CLOUDSHIELD:
        return "CloudShield";
    case EM_COREA_1ST:
        return "KIPO-KAIST Core-A 1st gen.";
    case EM_COREA_2ND:
        return "KIPO-KAIST Core-A 2nd gen.";
    case EM_ARCV2:
        return "Synopsys ARCv2 ISA.";
    case EM_OPEN8:
        return "Open8 RISC";
    case EM_RL78:
        return "Renesas RL78";
    case EM_VIDEOCORE5:
        return "Broadcom VideoCore V";
    case EM_78KOR:
        return "Renesas 78KOR";
    case EM_56800EX:
        return "Freescale 56800EX DSC";
    case EM_BA1:
        return "Beyond BA1";
    case EM_BA2:
        return "Beyond BA2";
    case EM_XCORE:
        return "XMOS xCORE";
    case EM_MCHP_PIC:
        return "Microchip 8-bit PIC";
    case EM_INTELGT:
        return "Intel Graphics Technology";
    case EM_KM32:
        return "KM211 KM32";
    case EM_KMX32:
        return "KM211 KMX32";
    case EM_EMX16:
        return "KM211 KMX16";
    case EM_EMX8:
        return "KM211 KMX8";
    case EM_KVARC:
        return "KM211 KVARC";
    case EM_CDP:
        return "Paneve CDP";
    case EM_COGE:
        return "Cognitive Smart Memory Processor";
    case EM_COOL:
        return "Bluechip CoolEngine";
    case EM_NORC:
        return "Nanoradio Optimized RISC";
    case EM_CSR_KALIMBA:
        return "CSR Kalimba";
    case EM_Z80:
        return "Zilog Z80";
    case EM_VISIUM:
        return "Controls and Data Services VISIUMcore";
    case EM_FT32:
        return "FTDI Chip FT32";
    case EM_MOXIE:
        return "Moxie processor";
    case EM_AVR:
        return "Atmel AVR 8-bit microcontroller";
    case EM_OPENRISC:
        return "OpenRISC 32-bit embedded processor";
    case EM_XTENSA:
        return "Tensilica Xtensa Architecture";
    case EM_MICROBLAZE:
        return "Xilinx MicroBlaze";
    case EM_CUDA:
        return "NVIDIA CUDA";
    case EM_AMDGPU:
        return "AMD GPU";
    case EM_RISCV:
        return "RISC-V";
    case EM_BPF:
        return "Linux BPF";
    case EM_CSKY:
        return "C-SKY";
    case EM_LOONGARCH:
        return "LoongArch";
    case EM_ARC_COMPACT:
        return "ARC International ARCompact";
    default:
        return "Unknown machine";
    }
}

const char *eiOSABIToString(uint32_t t)
{
    switch (t)
    {
    case ELFOSABI_NONE:
        return "UNIX - System V";
    case ELFOSABI_HPUX:
        return "HP-UX";
    case ELFOSABI_NETBSD:
        return "NetBSD";
    case ELFOSABI_LINUX:
        return "Linux";
    case ELFOSABI_SOLARIS:
        return "Solaris";
    case ELFOSABI_AIX:
        return "AIX";
    case ELFOSABI_IRIX:
        return "IRIX";
    case ELFOSABI_FREEBSD:
        return "FreeBSD";
    case ELFOSABI_TRU64:
        return "TRU64 UNIX";
    case ELFOSABI_MODESTO:
        return "Novell Modesto";
    case ELFOSABI_OPENBSD:
        return "OpenBSD";
    case ELFOSABI_ARM_AEABI:
        return "ARM EABI";
    case ELFOSABI_ARM:
        return "ARM";
    case ELFOSABI_STANDALONE:
        return "Standalone (embedded) application";
    default:
        return "Unknown OS/ABI";
    }
}

// ###################################################################################################
// ######################################## Section Functions ########################################
// ###################################################################################################

void sectionNameToString(FILE *f, char *buffer, Elf32_Shdr *elf_sh, Elf32_Ehdr elf_h, int index)
{
    if (!buffer)
    {
        fprintf(stderr, "Error alloc\n");
        return;
    }
    int shstrtab_index = elf_h.e_shstrndx;

    // on place le curseur de lecture a l'offset de shstrtab_index
    fseek(f, elf_sh[shstrtab_index].sh_offset + elf_sh[index].sh_name, SEEK_SET);

    // on lit le nom de la section
    int i = 0;
    char c;
    do
    {
        fread(&c, 1, 1, f);
        buffer[i++] = c;
    } while (c != '\0' && i < 255);
    buffer[i] = '\0';
}

const char *sectionTypeToString(uint32_t sh_type)
{
    switch (sh_type)
    {
    case SHT_NULL:
        return "NULL";
    case SHT_PROGBITS:
        return "PROGBITS";
    case SHT_SYMTAB:
        return "SYMTAB";
    case SHT_STRTAB:
        return "STRTAB";
    case SHT_RELA:
        return "RELA";
    case SHT_HASH:
        return "HASH";
    case SHT_DYNAMIC:
        return "DYNAMIC";
    case SHT_NOTE:
        return "NOTE";
    case SHT_NOBITS:
        return "NOBITS";
    case SHT_REL:
        return "REL";
    case SHT_SHLIB:
        return "SHLIB";
    case SHT_DYNSYM:
        return "DYNSYM";
    case SHT_INIT_ARRAY:
        return "INIT_ARRAY";
    case SHT_FINI_ARRAY:
        return "FINI_ARRAY";
    case SHT_PREINIT_ARRAY:
        return "PREINIT_ARRAY";
    case SHT_GROUP:
        return "GROUP";
    case SHT_SYMTAB_SHNDX:
        return "SYMTAB_SHNDX";
    case SHT_LOOS:
        return "LOOS";
    case SHT_LOPROC:
        return "LOPROC";
    case SHT_HIPROC:
        return "HIPROC";
    case SHT_LOUSER:
        return "LOUSER";
    case SHT_HIUSER:
        return "HIUSER";
    case SHT_GNU_ATTRIBUTES:
        return "GNU_ATTRIBUTES";
    case SHT_GNU_HASH:
        return "GNU_HASH";
    case SHT_GNU_LIBLIST:
        return "GNU_LIBLIST";
    case SHT_CHECKSUM:
        return "CHECKSUM";
    case SHT_LOSUNW:
        return "LOSUNW";
    case SHT_SUNW_COMDAT:
        return "SUNW_COMDAT";
    case SHT_SUNW_syminfo:
        return "SUNW_syminfo";
    case SHT_GNU_verdef:
        return "GNU_verdef";
    case SHT_GNU_verneed:
        return "GNU_verneed";
    case SHT_GNU_versym:
        return "GNU_versym";
    case SHT_ARM_EXIDX:
        return "ARM_EXIDX";
    case SHT_ARM_PREEMPTMAP:
        return "ARM_PREEMPTMAP";
    case SHT_ARM_ATTRIBUTES:
        return "ARM_ATTRIBUTES";
    default:
        return "UNKNOWN";
    }
}

const char *sectionFlagsToString(uint32_t flags)
{
    static char buf[32];
    uint32_t pos = 0;

    if (flags & SHF_WRITE)
        buf[pos++] = 'W';

    if (flags & SHF_ALLOC)
        buf[pos++] = 'A';

    if (flags & SHF_EXECINSTR)
        buf[pos++] = 'X';

    if (flags & SHF_MERGE)
        buf[pos++] = 'M';

    if (flags & SHF_STRINGS)
        buf[pos++] = 'S';

    if (flags & SHF_INFO_LINK)
        buf[pos++] = 'I';

    if (flags & SHF_LINK_ORDER)
        buf[pos++] = 'L';

    if (flags & SHF_OS_NONCONFORMING)
        buf[pos++] = 'O';

    if (flags & SHF_GROUP)
        buf[pos++] = 'G';

    if (flags & SHF_TLS)
        buf[pos++] = 'T';

    if (flags & SHF_COMPRESSED)
        buf[pos++] = 'C';

    if (flags & SHF_EXCLUDE)
        buf[pos++] = 'E';

    if (flags & SHF_MASKOS)
        buf[pos++] = 'o';

    if (flags & SHF_MASKPROC)
        buf[pos++] = 'p';

    buf[pos] = '\0';
    return buf;
}

int ind_Section(FILE *f, Elf32_Ehdr elf_h, Elf32_Shdr *elf_sh, char *name)
{
    int ind = -1;
    int nb_section = elf_h.e_shnum;
    char *str = calloc(1, 100);
    for (int i = 0; i < nb_section; i++)
    {
        sectionNameToString(f, str, elf_sh, elf_h, i);
        if (!strcmp(name, str))
        {
            ind = i;
            break;
        }
    }
    free(str);
    return ind;
}

// ###################################################################################################
// ######################################## Symbole Functions ########################################
// ###################################################################################################

void symbolNameToString(FILE *f, char *buffer, Elf32_Shdr *elf_sh, Elf32_Ehdr elf_h, Elf32_Sym *elf_st, int index)
{
    // gestion erreur fichier / elfHeader / elf_sh
    if (f == NULL)
    {
        printf("Fichier invalide\n");
        return;
    }

    int strtab_index = ind_Section(f, elf_h, elf_sh, ".strtab");

    // on place le curseur de lecture a l'offset de strtab_index

    fseek(f, elf_sh[strtab_index].sh_offset + index, SEEK_SET);

    // on lit le nom de la section
    int i = 0;
    char c;
    do
    {
        fread(&c, 1, 1, f);
        buffer[i++] = c;
    } while (c != '\0' && i < 255);
    buffer[i] = '\0';
}

const char *symboleTypeToString(uint8_t type)
{
    switch (type)
    {
    case STT_NOTYPE:
        return "NOTYPE";
    case STT_OBJECT:
        return "OBJECT";
    case STT_FUNC:
        return "FUNC";
    case STT_SECTION:
        return "SECTION";
    case STT_FILE:
        return "FILE";
    case STT_COMMON:
        return "COMMON";
    case STT_TLS:
        return "TLS";
    case STT_LOOS:
        return "LOOS";
    case STT_HIOS:
        return "HIOS";
    case STT_LOPROC:
        return "LOPROC";
    case STT_HIPROC:
        return "HIPROC";
    default:
        return "UNKNOWN";
    }
}

const char *symboleBindToString(uint8_t bind)
{
    switch (bind)
    {
    case STB_LOCAL:
        return "LOCAL";
    case STB_GLOBAL:
        return "GLOBAL";
    case STB_WEAK:
        return "WEAK";
    case STB_LOOS:
        return "LOOS";
    case STB_HIOS:
        return "HIOS";
    case STB_LOPROC:
        return "LOPROC";
    case STB_HIPROC:
        return "HIPROC";
    default:
        return "UNKNOWN";
    }
}

const char *symboleVisToString(uint8_t vis)
{
    switch (vis & 0x3)
    {
    case STV_DEFAULT:
        return "DEFAULT";
    case STV_INTERNAL:
        return "INTERNAL";
    case STV_HIDDEN:
        return "HIDDEN";
    case STV_PROTECTED:
        return "PROTECTED";
    default:
        return "UNKNOWN";
    }
}

const char *symboleNdxToString(uint16_t ndx)
{
    if (ndx == SHN_UNDEF)
        return "UND";
    else if (ndx == SHN_ABS)
        return "ABS";
    else if (ndx == SHN_COMMON)
        return "COM";
    else if (ndx >= SHN_LORESERVE && ndx <= SHN_HIRESERVE)
        return "RES";
    else
    {
        static char buf[6];
        snprintf(buf, sizeof(buf), "%d", ndx);
        return buf;
    }
}

// ####################################################################################################
// ######################################## Relocation Functions ######################################
// ####################################################################################################

// add a case for each relocation type above
// do it for ARM architecture only
// all in one go
const char *relocTypeToString(uint32_t type)
{
    switch (type)
    {
    case R_ARM_NONE:
        return "R_ARM_NONE";
    case R_ARM_PC24:
        return "R_ARM_PC24";
    case R_ARM_ABS32:
        return "R_ARM_ABS32";
    case R_ARM_REL32:
        return "R_ARM_REL32";
    case R_ARM_PC13:
        return "R_ARM_PC13";
    case R_ARM_ABS16:
        return "R_ARM_ABS16";
    case R_ARM_ABS12:
        return "R_ARM_ABS12";
    case R_ARM_THM_ABS5:
        return "R_ARM_THM_ABS5";
    case R_ARM_ABS8:
        return "R_ARM_ABS8";
    case R_ARM_SBREL32:
        return "R_ARM_SBREL32";
    case R_ARM_THM_PC22:
        return "R_ARM_THM_PC22";
    case R_ARM_THM_PC8:
        return "R_ARM_THM_PC8";
    case R_ARM_AMP_VCALL9:
        return "R_ARM_AMP_VCALL9";
 
    case R_ARM_TLS_DESC:
        return "R_ARM_TLS_DESC";
    case R_ARM_THM_SWI8:
        return "R_ARM_THM_SWI8";
    case R_ARM_XPC25:
        return "R_ARM_XPC25";
    case R_ARM_THM_XPC22:
        return "R_ARM_THM_XPC22";
    case R_ARM_TLS_DTPMOD32:
        return "R_ARM_TLS_DTPMOD32";
    case R_ARM_TLS_DTPOFF32:
        return "R_ARM_TLS_DTPOFF32";
    case R_ARM_TLS_TPOFF32:
        return "R_ARM_TLS_TPOFF32";
    case R_ARM_COPY:
        return "R_ARM_COPY";
    case R_ARM_GLOB_DAT:
        return "R_ARM_GLOB_DAT";
    case R_ARM_JUMP_SLOT:
        return "R_ARM_JUMP_SLOT";
    case R_ARM_RELATIVE:
        return "R_ARM_RELATIVE";
    case R_ARM_GOTOFF:
        return "R_ARM_GOTOFF";
    case R_ARM_GOTPC:
        return "R_ARM_GOTPC";
    case R_ARM_GOT32:
        return "R_ARM_GOT32";
    case R_ARM_PLT32:
        return "R_ARM_PLT32";
    case R_ARM_CALL:
        return "R_ARM_CALL";
    case R_ARM_JUMP24:
        return "R_ARM_JUMP24";
    case R_ARM_THM_JUMP24:
        return "R_ARM_THM_JUMP24";
    case R_ARM_BASE_ABS:
        return "R_ARM_BASE_ABS";
    case R_ARM_ALU_PCREL_7_0:
        return "R_ARM_ALU_PCREL_7_0";
    case R_ARM_ALU_PCREL_15_8:
        return "R_ARM_ALU_PCREL_15_8";
    case R_ARM_ALU_PCREL_23_15:
        return "R_ARM_ALU_PCREL_23_15";
    case R_ARM_LDR_SBREL_11_0:
        return "R_ARM_LDR_SBREL_11_0";
    case R_ARM_ALU_SBREL_19_12:
        return "R_ARM_ALU_SBREL_19_12";
    case R_ARM_ALU_SBREL_27_20:
        return "R_ARM_ALU_SBREL_27_20";
    case R_ARM_TARGET1:
        return "R_ARM_TARGET1";
    case R_ARM_SBREL31:
        return "R_ARM_SBREL31";
    case R_ARM_V4BX:
        return "R_ARM_V4BX";
    case R_ARM_TARGET2:
        return "R_ARM_TARGET2";
    case R_ARM_PREL31:
        return "R_ARM_PREL31";
    case R_ARM_MOVW_ABS_NC:
        return "R_ARM_MOVW_ABS_NC";
    case R_ARM_MOVT_ABS:
        return "R_ARM_MOVT_ABS";
    case R_ARM_MOVW_PREL_NC:
        return "R_ARM_MOVW_PREL_NC";
    case R_ARM_MOVT_PREL:
        return "R_ARM_MOVT_PREL";
    case R_ARM_THM_MOVW_ABS_NC:
        return "R_ARM_THM_MOVW_ABS_NC";
    case R_ARM_THM_MOVT_ABS:
        return "R_ARM_THM_MOVT_ABS";
    case R_ARM_THM_MOVW_PREL_NC:
        return "R_ARM_THM_MOVW_PREL_NC";
    case R_ARM_THM_MOVT_PREL:
        return "R_ARM_THM_MOVT_PREL";
    case R_ARM_THM_JUMP19:
        return "R_ARM_THM_JUMP19";
    case R_ARM_THM_JUMP6:
        return "R_ARM_THM_JUMP6";
    case R_ARM_THM_ALU_PREL_11_0:
        return "R_ARM_THM_ALU_PREL_11_0";
    case R_ARM_THM_PC12:
        return "R_ARM_THM_PC12";
    case R_ARM_ABS32_NOI:
        return "R_ARM_ABS32_NOI";
    case R_ARM_REL32_NOI:
        return "R_ARM_REL32_NOI";
    case R_ARM_ALU_PC_G0_NC:
        return "R_ARM_ALU_PC_G0_NC";
    case R_ARM_ALU_PC_G0:
        return "R_ARM_ALU_PC_G0";
    case R_ARM_ALU_PC_G1_NC:
        return "R_ARM_ALU_PC_G1_NC";
    case R_ARM_ALU_PC_G1:
        return "R_ARM_ALU_PC_G1";
    case R_ARM_ALU_PC_G2:
        return "R_ARM_ALU_PC_G2";
    case R_ARM_LDR_PC_G1:
        return "R_ARM_LDR_PC_G1";
    case R_ARM_LDR_PC_G2:
        return "R_ARM_LDR_PC_G2";
    case R_ARM_LDRS_PC_G0:
        return "R_ARM_LDRS_PC_G0";
    case R_ARM_LDRS_PC_G1:
        return "R_ARM_LDRS_PC_G1";
    case R_ARM_LDRS_PC_G2:
        return "R_ARM_LDRS_PC_G2";
    case R_ARM_LDC_PC_G0:
        return "R_ARM_LDC_PC_G0";
    case R_ARM_LDC_PC_G1:
        return "R_ARM_LDC_PC_G1";
    case R_ARM_LDC_PC_G2:
        return "R_ARM_LDC_PC_G2";
    case R_ARM_ALU_SB_G0_NC:
        return "R_ARM_ALU_SB_G0_NC";
    case R_ARM_ALU_SB_G0:
        return "R_ARM_ALU_SB_G0";
    case R_ARM_ALU_SB_G1_NC:
        return "R_ARM_ALU_SB_G1_NC";
    case R_ARM_ALU_SB_G1:
        return "R_ARM_ALU_SB_G1";
    case R_ARM_ALU_SB_G2:
        return "R_ARM_ALU_SB_G2";
    case R_ARM_LDR_SB_G0:
        return "R_ARM_LDR_SB_G0";
    case R_ARM_LDR_SB_G1:
        return "R_ARM_LDR_SB_G1";
    case R_ARM_LDR_SB_G2:
        return "R_ARM_LDR_SB_G2";
    case R_ARM_LDRS_SB_G0:
        return "R_ARM_LDRS_SB_G0";
    case R_ARM_LDRS_SB_G1:
        return "R_ARM_LDRS_SB_G1";
    case R_ARM_LDRS_SB_G2:
        return "R_ARM_LDRS_SB_G2";
    case R_ARM_LDC_SB_G0:
        return "R_ARM_LDC_SB_G0";
    case R_ARM_LDC_SB_G1:
        return "R_ARM_LDC_SB_G1";
    case R_ARM_LDC_SB_G2:
        return "R_ARM_LDC_SB_G2";
    case R_ARM_MOVW_BREL_NC:
        return "R_ARM_MOVW_BREL_NC";
    case R_ARM_MOVT_BREL:
        return "R_ARM_MOVT_BREL";
    case R_ARM_MOVW_BREL:
        return "R_ARM_MOVW_BREL";
    case R_ARM_THM_MOVW_BREL_NC:
        return "R_ARM_THM_MOVW_BREL_NC";
    case R_ARM_THM_MOVT_BREL:
        return "R_ARM_THM_MOVT_BREL";
    case R_ARM_THM_MOVW_BREL:
        return "R_ARM_THM_MOVW_BREL";
    case R_ARM_TLS_GOTDESC:
        return "R_ARM_TLS_GOTDESC";
    case R_ARM_TLS_CALL:
        return "R_ARM_TLS_CALL";
    case R_ARM_TLS_DESCSEQ:
        return "R_ARM_TLS_DESCSEQ";
    case R_ARM_THM_TLS_CALL:
        return "R_ARM_THM_TLS_CALL";
    case R_ARM_PLT32_ABS:
        return "R_ARM_PLT32_ABS";
    case R_ARM_GOT_ABS:
        return "R_ARM_GOT_ABS";
    case R_ARM_GOT_PREL:
        return "R_ARM_GOT_PREL";
    case R_ARM_GOT_BREL12:
        return "R_ARM_GOT_BREL12";
    case R_ARM_GOTOFF12:
        return "R_ARM_GOTOFF12";
    case R_ARM_GOTRELAX:
        return "R_ARM_GOTRELAX";
    case R_ARM_GNU_VTENTRY:
        return "R_ARM_GNU_VTENTRY";
    case R_ARM_GNU_VTINHERIT:
        return "R_ARM_GNU_VTINHERIT";
    case R_ARM_THM_PC11:
        return "R_ARM_THM_PC11";
    case R_ARM_THM_PC9:
        return "R_ARM_THM_PC9";
    case R_ARM_TLS_GD32:
        return "R_ARM_TLS_GD32";
    case R_ARM_TLS_LDM32:
        return "R_ARM_TLS_LDM32";
    case R_ARM_TLS_LDO32:
        return "R_ARM_TLS_LDO32";
    case R_ARM_TLS_IE32:
        return "R_ARM_TLS_IE32";
    case R_ARM_TLS_LE32:
        return "R_ARM_TLS_LE32";
    case R_ARM_TLS_LDO12:
        return "R_ARM_TLS_LDO12";
    case R_ARM_TLS_LE12:
        return "R_ARM_TLS_LE12";
    case R_ARM_TLS_IE12GP:
        return "R_ARM_TLS_IE12GP";
    case R_ARM_ME_TOO:
        return "R_ARM_ME_TOO";
    case R_ARM_THM_TLS_DESCSEQ16:
        return "R_ARM_THM_TLS_DESCSEQ16";
    case R_ARM_THM_TLS_DESCSEQ32:
        return "R_ARM_THM_TLS_DESCSEQ32";
    case R_ARM_THM_GOT_BREL12:
        return "R_ARM_THM_GOT_BREL12";
    case R_ARM_IRELATIVE:
        return "R_ARM_IRELATIVE";
    case R_ARM_RXPC25:
        return "R_ARM_RXPC25";
    case R_ARM_RSBREL32:
        return "R_ARM_RSBREL32";
    case R_ARM_THM_RPC22:
        return "R_ARM_THM_RPC22";
    case R_ARM_RREL32:
        return "R_ARM_RREL32";
    case R_ARM_RABS22:
        return "R_ARM_RABS22";
    case R_ARM_RPC24:
        return "R_ARM_RPC24";
    case R_ARM_RBASE:
        return "R_ARM_RBASE";
    case R_ARM_NUM:
        return "R_ARM_NUM";
    default:
        return "Unknown relocation type";
    }
}