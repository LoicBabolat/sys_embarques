
# Week 1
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

# Week 2


# Week 3

