
# Week 1
Bare metal : Aucun software par-dessus le hardware.
**Hardware :**
1. Des cœurs : pour les processus
2. De la mémoire
3. Des périphériques : Pour des services supplémentaires (WIFI, bluetooth, etc) - Dans notre cas, pour communiquer avec les périphériques on utilise les interruption, comme par exemple pour le module UART ou le module de TIMER

Nous n'allons pas utiliser de vrai board (machine), mais nous allons utiliser un hyperviseur qui émule la machine, QEMU dans notre cas.
### Linker Script

#### Code/Data Memory Layout

Board Memory :
- Code Region : Contient le code exécutable (instructions machine).
- Data Region : Contient les variables globales et statiques initialisées
- BSS Region : Contient les variables globales et statiques non initialisées (mises à zéro au démarrage).
- Stack Region : Contient les données temporaires liées à l'exécution des fonctions et des interruptions.

Lorsqu'un processeur démarre, il commence par consulter ce qui est à l'adresse 0x0, c'est donc à cet endroit qu'il faut faire rediriger vers l'initialisation du kernel (boot).

[Glossaire](Glossaire)
[Ressource - GDB](Ressource#GDB)
[Glossaire - Kernel](Glossaire#kernel) = noyau de système d'exploitation
[Glossaire - LinkerScript](Glossaire#LinkerScript)

Lorsqu'on dit qu'un système est 32bit, c'est que ses [[Glossaire#Word|word]] ont une taille de 32 bit. Voir pour des précisions [ici](https://www.reddit.com/r/computerscience/comments/19e4nzy/how_exactly_do_8bit16bit_32bit_etc_cpus_differ/?show=original).