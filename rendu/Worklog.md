
# Week 1
## Build

> What should the configuration of the GNU toolchain and the configuration of the QEMU be correlated ?

GNU Toolchain est ce qui permet de compiler du C et d'utiliser d'autres outils, cependant la GNU toolchain change en fonction de l'architecture du système. Donc si on utilisait différentes configurations, on ne pourrait pas utiliser les outils de la GNU toolchain.

--- 

> How are they correlated? What options need to be the same or similar ?

Ils ont besoin d'avoir le même CPU, et d'avoir la même mémoire layout

``` C
$(QEMU) -M $(MACHINE) -cpu $(QCPU) -m $(MEMORY) $(VGA) $(SERIAL) -device loader,file=$(BUILD)/kernel.elf
```

Les options 

| Variable | Utilisation dans la GNU toolchain         | Utilisation dans QEMU | Corrélation |
| -------- | ----------------------------------------- | --------------------- | ----------- |
| CPU      | Macro dans le code source (-DCPU=$(QCPU)) | -                     | <br>`false` |
| GCPU     | Flags de compilation (-mcpu=$(GCPU))      | -                     | `false`     |
| QCPU     | -                                         | -cpu $(QCPU)          | `true`      |
| MEMSIZE  | Macro dans le code source (-DMEMORY)      | -m $(MEMORY)          | `true`      |
| MACHINE  | -                                         | -M $(MACHINE)         | `false`     |


--- 

> Look at the correct linker script for the board `versatile`.
> Explain the different sections
> Explain why the linker script is "versatile" specific ?
> Make sure they are compatible with the memory map

La première section est pour la gestion des exceptions/interruption.
La 2ème contient le code exécutable des fichiers (.text)
Le fichier startup.o est placé en premier car il contient le code de démarrage (\_reset\_handler), qui est exécuté dès le début
La 3ème les variables initialisées (.data)
La 4ème les variables non initialisées (.bss)
La taille de cette section est définie par \_bss\_start et \_bss\_end, et elle est alignée sur 16 octets pour une efficacité maximale (comme expliqué dans le commentaire du script)
La 5ème contient les données temporaires liées à l'exécution des fonctions et des interruptions.

Il correspond à la memory map de la board `versatile`.
[[Système embarqué/HardWare - BareMetal/projet/Docs/DUI0225D_versatile_application_baseboard_arm926ej_s_ug-1.pdf|Lien Doc]] -> Slide 142

> **Question:** is the amount of SDRAM memory in the makefile correct? 

Non, il y a 128MB de SDRAM normalement dans la board versartile, dont 64MB pour le boot. Au lieu de seulement 16KB que nous avons défini dans notre cas


> **Question:** are the sections in the right place?

Oui, tout est dans le SDRAM, et dans la partie du bottom, celle utilisé pour le Boot.

> **Question:** why are the different flags given to the compiler?

In particular:
- what are these flags?
    ```make 
    -D$(CPU) -DMEMORY="($(MEMSIZE)*1024)
    ```

Cela indique le CPU et la taille de la mémoire (en octet) pour la toolchain GNU

- what are these flags?
    ```make 
    -nostdlib -ffreestanding
    ```

[nostdlib](https://gcc.gnu.org/onlinedocs/gcc-9.2.0/gcc/Link-Options.html#index-nostdlib)
Aucune librairie par défaut et aucun startup ne sont passés au linker. Seulement ceux que l'ont spécifies. 
[ffreestanding](https://gcc.gnu.org/onlinedocs/gcc-9.2.0/gcc/C-Dialect-Options.html#index-ffreestanding-1)
Lorqu'on cherche à avoir un environnement autonome. Cela d'indiquer au linker que les librairies par défaut ne sont pas disponibles.n

See [Language Standards Supported by GCC](https://gcc.gnu.org/onlinedocs/gcc-9.2.0/gcc/Standards.html#Standards), for details of freestanding and hosted environments.
- what are these flags
    ```make 
    -MT $@ -MMD -MP -MF $(BUILD)/$*.d
    ```

Ce sont des flags du compilateur gcc : https://gcc.gnu.org/onlinedocs/gcc/Preprocessor-Options.html#Preprocessor-Options

Dans un Makefile, `$@` est une variable automatique qui représente le nom de la cible (target) de la règle en cours d'exécution.

- `MT $@` : Spécifie le nom de la cible (fichier objet) dans le fichier de dépendances.
- `MMD` : Génère un fichier de dépendances (par exemple, main.d pour main.c).
- `MP` : Ajoute des cibles fantômes pour les en-têtes.
- `MF $(BUILD)/$*.d` : Spécifie le nom du fichier de dépendances généré (par exemple, build/main.d).

- what is the line?
    ```make 
    -include $(wildcard $(BUILD)/*.d)
    ```
https://www.gnu.org/software/make/manual/make.html#Using-Wildcard-Characters-in-File-Names 

Les char wildcard permette dans des fichier make qui permet de récupérer des fichiers de manière générique. Pour l'utiliser dans les options d'une commande (-include dans ce cas), il faut utiliser la syntaxe $(wildcard ...).
Dans notre cas on inclue tous les fichier qui finisse par .d qui sont dans le build, ce sont les fichiers qui contiennent les dépendance à inclure. Ces fichiers n'existent pas avant la compilation, on peut donc pas les inclure plus tôt.

> **Question:** why are the different flags given to the linker?

```make
  -nostdlib -static
```

nostdlib dit au linker de ne pas inclure les librairies santard.
static permet d'inclure les fichier de manière statique, c'est à dire que même les librairies sont compilé et ajouté au binaire final

> **Question:** what is the "-g" flag given to both the compiler and linker?


> **Question:** is the "-g" flag necessary to execute the code?

<p style="color:red;">Faire toutes les question de du fichier build de week1 !!</p>


## Execution

>**Question:** did you understand the exception vector?



>**Question:** did you understand the BSS section initialization?

>**Question:** did you understand why there is a stack and where it is and
how it grows?

<p style="color:red;">Temporaire !!! </p>

1. **Exception Vector**
**Understanding**: Yes, I understand the exception vector. In ARM architectures, the exception vector is a table of addresses that the processor jumps to when specific exceptions or interrupts occur. This is typically located at the start of memory (address 0x00000000 for ARM).
**Key Points:**
 - The exception vector contains addresses for handlers like Reset, Undefined Instruction, Software Interrupt (SWI), Prefetch Abort, Data Abort, IRQ, and FIQ.
- In your startup.s file, you likely have a section that defines these vectors, pointing to appropriate handler functions.
- The Reset vector is particularly important as it's the first code executed when the system starts.

2. **BSS Section Initialization**
**Understanding**: Yes, I understand the BSS section initialization. The BSS (Block Started by Symbol) section is used for uninitialized global and static variables.
**Key Points:**
- The BSS section doesn't occupy space in the binary file but reserves space in memory at runtime.
- During startup, the BSS section must be initialized to zero. This is typically done by:
	1. Defining symbols in the linker script (__bss_start__, __bss_end__) to mark the BSS section boundaries.
	2. Writing assembly code in startup.s to loop through the BSS section and set all bytes to zero.
- This initialization is crucial because C/C++ standards require global/static variables to be zero-initialized if not explicitly initialized.

2. **Stack - Location, Purpose, and Growth**
**Understanding**: Yes, I understand the stack's role, location, and growth direction.
**Key Points:**
- Purpose: The stack is used for:
	- Storing local variables and function arguments
	- Saving return addresses and processor state during function calls
	- Temporary storage during interrupt handling

- Location:
	- The stack is typically placed at the end of RAM (highest memory address) in embedded systems.
	- In your linker script (versatile.ld), you likely have a definition like: `\_stack\_start = ORIGIN(RAM) + LENGTH(RAM);`
	- The initial stack pointer is set to this address during startup.
- Growth Direction:
	- On ARM architectures, the stack grows downward (from high addresses to low addresses).
	- This is why the stack pointer is initialized to the highest RAM address and decreases as data is pushed onto the stack.
- Initialization:
	- In `startup.s`, you'll typically see code that sets the stack pointer (SP) to the predefined `\_stack\_start` address.
	- Different processor modes (User, FIQ, IRQ, etc.) may have separate stack pointers.


> **Question:** explain the above loop.

C'est un boucle infinie. On défini une variable c pour stocké les character que l'on va recevoir avec uart_receive.
Ensuite on stocke la valeur reçu via une interface UART, UART0 dans notre cas. Si cette valeur ne contenait aucun byte, alors on saute à la prochaine itération.
S'il y avait un byte, on regarde si le byte est égale à 13, qui est la valeur décimal d'un retour chariot en ASCII, alors on envoie \r et \n qui permette de faire un retour chariot.
Si la valeur est différente de 13, on envoie la valeur de via uart_send.

> **Question:** what are the bytes flowing back and forth through the UART0? 

Les bytes reçuent sont ceux que l'on rentre par le terminal, ils sont lu un par un.
Ensuite on renvoie le même character avec uart_send, sauf pour \r qui devient \r\n.

> **Question:** what is the printing of "Zzzz...." telling you? 

Qu'il y a eu 50 millions de tours d'horloge sans que l'on rentre un character non vide.


## Debugging

> **Question:** explain why the `kernel.elf` is larger than the `kernel.bin`

- ELF File (`kernel.elf`)
	- **Format**: Executable and Linkable Format (ELF)
	- **Purpose**: Contains debugging information, symbol tables, and metadata
	- **Size**: Larger because it includes:
	  - Debugging symbols (function names, variable names, line numbers)
	  - Symbol tables for linking and debugging
	  - Section headers and program headers
	  - Relocation information
	  - Other metadata needed for debugging and analysis

- Binary File (`kernel.bin`)
	- **Format**: Raw binary format
	- **Purpose**: Contains only the executable code and data
	- **Size**: Smaller because it contains only:
	  - The actual machine code that will be executed
	  - Initialized data sections
	  - No debugging information or metadata

> **Question:** explain the code in the function `check_memory`

Cette fonciton sert à vérifier la dernière la plus haute adresse utilisé reste inférieur à l'adresse maximum possible dans le système. 
Si on dépasse, alors on passe la main à la fonction panic qui doit mettre en veille le processeur avant qu'il soit à nouveau accessible, mais pour l'instant elle n'est pas implémentée

# Week 2



# Week 3

## A faire

1. add stack (irs) (linker script)
2. Integrate isr h/c/s
3. suite
	- struct handler & cookies
	- isr.c
4. Turn on interrupt
	1. UART -> vérifier que UART demande bien l'interrupt avant de passer à la suite
	2. VIC -> Pareil que UART
	3. CPU




# Week 4



# Timer Interrupt

J'ajoute l'adresse de base des timer dans mon fichier timer.h.
Les adresse sont donnée à la slide 139 de ce [document](../Docs/DUI0225D_versatile_application_baseboard_arm926ej_s_ug-1.pdf).

Ensuite il faut faire la même qui a été faite pour le uart, c'est à dire enable les interrupt au niveau du timer. Pour cela, il faut utiliser la document du timer ([ici](../Docs/ARM-Dual-Timer-Module-SP804-DDI0271.pdf)), notamment à la page 34 pour la liste des registres de ce module.
Les registre qui nous intéressent sont Timer1Control (pour enable le module et pour enable l'interrupt), le TimerXIntClr pour clear l'interrupt après un interrupt (comme pour uart), et les TimerXRIS et TimerXMIS pour read les interrupt, raw pour TimerXRIS et masked pour TimerXMIS.

Dans Timer1Control, nous dévons let bit 7 a 1 pour enable le module, et le bit 5 à 1 pour enable les interrupt

Mon but est de créer un ajout qui incrémente à chaque millisecond, et afficher ce timer seulement lorsque on appuie sur `enter`. 
Pour ça, j'ai mis le timer en mode periodic en mettant le bit 6 du TimerXControl à 1. Grâce à ce mode je peux définir un TimerXLoad, le nombre que je mets dans ce registre sera décrémenté à chaque tour d'horloge et déclenchera un interrupt lorsqu'il atteind 0, puis recommence. En me basant sur la fonction wait défini dans le main, j'en déduit que 1000000 de tour d'horloge équivaut à 1 seconde, donc pour avoir un counter qui incrémente chaque millisecond je défini TimerXLoad à 1000.
Ensuite j'ai défini une fonction display_time dans le fichier console.c pour afficher le temps courant en fin de ligne.