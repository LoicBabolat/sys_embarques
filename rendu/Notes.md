# Cours
Bare metal : Aucun software par-dessus le hardware.
**Hardware** :
1. Des cœurs : pour les processus
2. De la mémoire
3. Des périphériques : Pour des services supplémentaires (WIFI, bluetooth, etc)

Nous n'allons pas utiliser de vrai board (machine), mais nous allons utiliser un hyperviseur qui émule la machine, QEMU dans notre cas.
### Linker Script

#### Code/Data Memory Layout

<p style="color:red;">À revoir !!</p>
Board Memory :
- Code Region : Contient le code exécutable (instructions machine).
- Data Region : Contient les variables globales et statiques initialisées
- BSS Region : Contient les variables globales et statiques non initialisées (mises à zéro au démarrage).
- Stack Region : Contient les données temporaires liées à l'exécution des fonctions et des interruptions.

Lorsqu'un processeur démarre, il commence par consulter ce qui est à l'adresse 0x0, c'est donc à cet endroit qu'il faut faire rediriger vers l'initialisation du kernel (boot).

<p style="color:red;">Revoir la diapo et tous les termes (GDB, GNU, kernel, linkerScript, etc)</p>
[[Glossaire#GNU|GNU]]
[[Ressource#GDB|GDB]]
[[Glossaire#kernel|Kernel]] = noyau de système d'exploitation
[[Glossaire#Linker Script|LinkerScript]]
<p style="color:red;">Comprendre l'hardware (32 bit et autres)</p>
Lorsqu'on dit qu'un système est 32bit, c'est que ses [[Glossaire#Word|word]] ont une taille de 32 bit. Voir pour des précisions [ici](https://www.reddit.com/r/computerscience/comments/19e4nzy/how_exactly_do_8bit16bit_32bit_etc_cpus_differ/?show=original).
# Worklog

## Sommaire

- [[#Réponse|Réponse Worklog]]
- [[Glossaire]]
- [[Ressource]]
## Réponse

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
Lorqu'on cherche à avoir un environnement autonome. Cela d'indiquer au linker que les librairies par défaut ne sont pas disponibles.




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

**Question:** why are the different flags given to the linker?

```make
  -nostdlib -static
```


<p style="color:red;">Faire toutes les question de du fichier build de week1 !!</p>

