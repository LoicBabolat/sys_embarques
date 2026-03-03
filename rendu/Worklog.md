
# Week 1
## Build

> What should the configuration of the GNU toolchain and the configuration of the QEMU be correlated ?

GNU Toolchain est ce qui permet de compiler du C et d'utiliser d'autres outils lié à l'exécution ou au debug, cependant la GNU toolchain est adaptée en fonction de l'architecture du système. Donc si on utilisait différentes configurations pour GNU et QEMU, on ne pourrait pas utiliser les outils de la GNU toolchain.

--- 

> How are they correlated? What options need to be the same or similar ?

La toolchain doit être liée à la board utilisé par QEMU, plus précisément au CPU utilisé (TOOLCHAIN et BOARD/CPU). La taille mémoire doit être la même pour les deux (MEMORY et -DMEMORY). Le CPU doit être le même pour QEMU et GNU (GCPU et QCPU). 
On peut voir tout cela avec les paramètres utilisé dans la commande pour lancer QEMU. :

``` C
$(QEMU) -M $(MACHINE) -cpu $(QCPU) -m $(MEMORY) $(VGA) $(SERIAL) -device loader,file=$(BUILD)/kernel.elf
```


> Look at the correct linker script for the board `versatile`.
> Explain the different sections
> Explain why the linker script is "versatile" specific ?
> Make sure they are compatible with the memory map

1. La première section est pour la gestion des exceptions/interruption.  Elle est placée à l'adresse 0x00000000 comme requis par l'architecture ARM et contient les adresses des handlers défini dans `expection.o` (`exception.s` avant compilation)
2. La 2ème contient le code exécutable des fichiers (.text)
   Le fichier startup.o est placé en premier car il contient le code de démarrage (\_reset\_handler), qui est exécuté dès que le processeur sort de reset.
3. La 3ème les variables initialisées (.data)
4. La 4ème les variables non initialisées (.bss)
   La taille de cette section est définie par \_bss\_start et \_bss\_end, et elle est alignée sur 16 octets pour une efficacité maximale (comme expliqué dans le commentaire du script)
5. La 5ème contient les données temporaires liées à l'exécution des fonctions et des interruptions.
   Elle est placée à la fin de la mémoire (adresse la plus haute) et croît vers le bas (vers les adresses plus basses), comme le requiert l'architecture ARM

Il est spécifique à verstatile car il doit corresondre à la memory map pour fonctionner, et cette memory map est spécifique à `versatile`, que ce soit pour gérer les vecteur d'erreur ou d'interruption, ou le MMIO pour gérer les périphériques (UART, TIMER, ...)
On peut le vérifier avec la Doc : [Lien doc](../Docs/DUI0225D_versatile_application_baseboard_arm926ej_s_ug-1.pdf) -> Slide 142

> **Question:** is the amount of SDRAM memory in the makefile correct ?

D'après la document page 142 encore une fois, la SDRAM de la board est censé allé de l'adresse 0x00000000 à l'adresse 0x08000000. Donc la taille de la SDRAM est censé être :
0x08000000 = 134217728 = 128 * 1024² = 128 MiB. 
Donc la taille de la SDRAM devrait être 128 MiB or nous avons seulement 16KiB dans notre cas. 
Pour la conversion : [GiB explication](Glossaire#GiB_Explication)
On peut également trouver l'information page 30 de la documentation : *128MB of 32-bit wide SDRAM*

> **Question:** are the sections in the right place?

**Vérification** :
- Toutes les sections tiennent dans les 128MB de SDRAM (0x00000000-0x07FF
- Aucune section ne chevauche une autre
- Les alignements sont respectés

> **Question:** why are the different flags given to the compiler?

In particular:
- what are these flags?
    ```make 
    -D$(CPU) -DMEMORY="($(MEMSIZE)*1024)
    ```

Cela indique le CPU et la taille de la mémoire (en Byte au lieu de KiB) pour la toolchain GNU

- what are these flags?
    ```make 
    -nostdlib -ffreestanding
    ```

[nostdlib](https://gcc.gnu.org/onlinedocs/gcc-9.2.0/gcc/Link-Options.html#index-nostdlib)
Aucune librairie par défaut et aucun startup ne sont passés au linker. Seulement ceux que l'ont spécifies. 
[ffreestanding](https://gcc.gnu.org/onlinedocs/gcc-9.2.0/gcc/C-Dialect-Options.html#index-ffreestanding-1)
Lorqu'on cherche à avoir un environnement autonome. Cela d'indiquer au linker que les librairies par défaut ne sont pas disponibles.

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

[Doc](https://www.gnu.org/software/make/manual/make.html#Using-Wildcard-Characters-in-File-Names )

Les char wildcard permette dans des fichier make de récupérer des fichiers de manière générique. Pour l'utiliser dans les options d'une commande (-include dans ce cas), il faut utiliser la syntaxe $(wildcard ...).
Dans notre cas on inclue tous les fichier qui finisse par .d qui sont dans le build, ce sont les fichiers qui contiennent les dépendance à inclure. Ces fichiers n'existent pas avant la compilation, on peut donc pas les inclure plus tôt.

> **Question:** why are the different flags given to the linker?

```make
  -nostdlib -static
```

nostdlib dit au linker de ne pas inclure les librairies santard.
static permet d'inclure les fichier de manière statique, c'est à dire que même les librairies sont compilé et ajouté au binaire final

> **Question:** what is the "-g" flag given to both the compiler and linker?
> **Question:** is the "-g" flag necessary to execute the code?

[Doc GNU](https://gcc.gnu.org/onlinedocs/gcc/Debugging-Options.html#index-g)

Ce flag ajoute des informations que l'on pourra utiliser avec GDB, il n'est pas nécessaire mais le debuggage plus simple.


## Execution

>**Question:** did you understand the exception vector?

Ce sont des adresses auxquelles le processeur saute, lorsqu'une exception se produit, il saute à l'exception correspondante. 
On définit les adresses des handler pour chaque exceptions une par une à partir de l'adresse 0x00000000,  puisque ce fichier est exécuté à cette adresse. Les exceptions sont défini dans cette [Doc](../Docs/DDI01001-ARMv5_Architecture_Reference_Manual.pdf) -> Slide 54. 
Donc lorsque l'exception se produit, lee processeur saute directement à l'adresse du handler correspondant

>**Question:** did you understand the BSS section initialization?

 C'est la section contenant les variables globales et statiques non initialisées. Elle doit être mise à zéro au démarrage. Dans notre système:
 1. Le linker script définit \_\_bss_start\_\_ et \_\_bss_end\_\_
 2. Le code de startup (dans startup.s) contient une boucle qui met tous les octets à zéro entre ces deux adresses

>**Question:** did you understand why there is a stack and where it is and
>how it grows?

- Pourquoi: Elle stocke les variables locales, les adresses de retour, et l'état du processeur pendant les appels de fonction et les interruptions
- Où: Placée à la fin de la mémoire (adresse la plus haute) dans notre linker script
- Croissance: Elle croît vers le bas (vers les adresses plus basses) - c'est la convention ARM

``` c
while (1) {
    uint8_t c;
    if (0==uart_receive(UART0,&c))
      continue;
    if (c == 13) {
      uart_send(UART0, '\r');
      uart_send(UART0, '\n');
    } else {
      uart_send(UART0, c);
    }
  }
```
 
  
> **Question:** explain the above loop.

C'est un boucle infinie. On défini une variable c pour stocké les character que l'on va recevoir avec uart_receive.
Ensuite on stocke la valeur reçu via une interface UART, UART0 dans notre cas. Si cette valeur ne contenait aucun byte, alors on saute à la prochaine itération.
S'il y avait un byte, on regarde si le byte est égale à 13, qui est la valeur décimal d'un retour chariot en ASCII, alors on envoie \r et \n qui permette de faire un retour chariot.
Si la valeur est différente de 13, on envoie la valeur de via uart_send.

> **Question:** what are the bytes flowing back and forth through the UART0? 

Les bytes reçuent sont ceux que l'on reçoit après avoir cliqué sur le clavier, qui sont ensuite envoyer par UART, ils sont lu un par un.
Ensuite on renvoie le byte que l'on veut afficher avec uart_send.
UART ne sait pas quoi des bytes qu'il reçoit à part les écrire en mémoire, il faut donc lui renvoyer pour qu'il les affiches.

> **Question:** what is the printing of "Zzzz...." telling you? 

Qu'il y a eu 50 millions de tours d'horloge sans que l'on rentre un character non vide.


## Debugging

> **Question:** explain why the `kernel.elf` is larger than the `kernel.bin`

Le fichier ELF est utilisé pendant le développement pour le débogage et l'analyse, tandis que le fichier binaire est la version optimisée pour l'exécution sur la cible embarquée. La conversion se fait avec objcopy qui supprime toutes les informations non essentielles à l'exécution.

> **Question:** explain the code in the function `check_memory`

Cette fonciton sert à vérifier si la plus haute adresse utilisé reste inférieur à l'adresse maximum possible dans le système. 
Si on dépasse, alors on passe la main à la fonction panic qui doit mettre en veille le processeur avant qu'il soit à nouveau accessible, mais pour l'instant elle n'est pas implémentée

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




# Timer Interrupt

J'ajoute l'adresse de base des timer dans mon fichier timer.h.
Les adresse sont donnée à la slide 139 de ce [document](../Docs/DUI0225D_versatile_application_baseboard_arm926ej_s_ug-1.pdf).

Ensuite il faut faire la même qui a été faite pour le uart, c'est à dire enable les interrupt au niveau du timer. Pour cela, il faut utiliser la document du timer ([ici](../Docs/ARM-Dual-Timer-Module-SP804-DDI0271.pdf)), notamment à la page 34 pour la liste des registres de ce module.
Les registre qui nous intéressent sont Timer1Control (pour enable le module et pour enable l'interrupt), le TimerXIntClr pour clear l'interrupt après un interrupt (comme pour uart), et les TimerXRIS et TimerXMIS pour read les interrupt, raw pour TimerXRIS et masked pour TimerXMIS.

Dans Timer1Control, nous dévons let bit 7 a 1 pour enable le module, et le bit 5 à 1 pour enable les interrupt

Mon but est de créer un ajout qui incrémente à chaque millisecond, et afficher ce timer seulement lorsque on appuie sur `enter`. 
Pour ça, j'ai mis le timer en mode periodic en mettant le bit 6 du TimerXControl à 1. Grâce à ce mode je peux définir un TimerXLoad, le nombre que je mets dans ce registre sera décrémenté à chaque tour d'horloge et déclenchera un interrupt lorsqu'il atteind 0, puis recommence. En me basant sur la fonction wait défini dans le main, j'en déduit que 1000000 de tour d'horloge équivaut à 1 seconde, donc pour avoir un counter qui incrémente chaque millisecond je défini TimerXLoad à 1000.
Ensuite j'ai défini une fonction display_time dans le fichier console.c pour afficher le temps courant en fin de ligne.

## Stream 

J'ai implémenté un système de streams orienté événements pour gérer les E/S UART de manière asynchrone. Le système utilise un ring buffer et des listeners pour découpler les interruptions.

Cependant, je n'ai pas eu le temps d'implémenter complètement la gestion des interruptions TX pour le moment. Le système actuel utilise une approche simplifiée où seul le RX est géré par interruptions, tandis que le TX utilise encore une approche plus basique. Cette implémentation suit le modèle événementiel présenté dans les slides tout en restant fonctionnelle pour les besoins actuels du projet.

## Console

Pour afficher les données, j'utilise simplement une fonction console_echo que j'ai créé, qui affiche les byte passé en paramètre, et regarde si la suite de byte resemble à une command `ESC`, comme `ENTER` ou `DELETE`.

Ensuite j'ai créé dans un autre fichier `console_cmd.c` le gestion des commandes envoyé au terminal. Dans ce fichier je lis la string avant le premier espace et regarde si ça correspond à une commande existante, malheureusement je n'ai pas eu le temps de faire plus de command que la commande `davinci`.
Donc en testant vous devrier avoir un résultat comme celui ci-dessous :

``` sh
$ kjk                                                    
																Timer: 1673 ms 
Unknown command: 
$ davinci hello   
																Timer: 9325 ms 
Da Vinci says: olleh
```