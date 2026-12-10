BookMatch : une application de recommandation personnalisée de livres, codée en C.



L'utilisateur choisit un genre et/ou un thème, et l'application calcule un score de pertinence pour chaque livre du catalogue, puis affiche les meilleurs résultats. 
Tout fonctionne en local, à partir d'un fichier CSV fourni


Projet réalisé par Thivien KANDASAMY, Cherihane ADAM, Mohamed Reda BENBETKA

FONCTIONNALITES : 

1. Chargement d'un catalogue de livres depuis un fichier CSV.
2. Stockage des livres en mémoire (tableau dynamique).
3. Choix des préférences : un genre (boutons) et un thème (saisie libre).
4. Calcul d'un "score de pertinence" (genre +5, thème +3,...)
5. Classement des livres du plus pertinent au moins pertinent.
6. Consultation de l'ensemble du catalogue
7. Recherche d'un livre par titre ou auteur.
8. Messages clairs quand aucun résultat ne correspond.
9.Bascule en mode console automatiquement en cas d'erreur SDL
---

DEPENDANCES : Compilateur C (gcc), le paquet "make", SDL2 et SDL2_ttf
Les polices sont fournies dans le dossier assets

LANCEMENT : pour lancer ce projet, vous devez d'abord le compiler sur un appareil capable de compiler en Langage C : 

Exécutez la commande "make run" sur votre compilateur à la racine du projet. 
Vous pouvez exécuter "make clean" pour supprimer les fichiers compilés et ne conserver que l'exécutable




---

Planning et répartition : 
 
Le projet a été découpé entre les 3 étudiants autour de 3 grands axes pour produire une application fonctionnelle :
Thivien : réalisation de la partie graphique 
Cherihane : réalisation du moteur de recherche 
Reda : réalisation des structures liées au catalogue (implémentation, tests, etc...)

La répartition s'est faite de manière assez naturelle : Thivien souhaitait réaliser l'aspect graphique pour gagner en expérience puisqu'il n'en n'a jamais faite, Cherihane au vu de ces connaissances en algorithmie a choisi naturellement la conception du moteur de recherche, tandis que Reda souhaitait implémenter les fonctionnalités liées à l'import d'un fichier externe.

Au niveau planning, un premier "rush" a été fait pour l'envoi du POC. Chacun a ensuite avancé de son côté, tout en communiquant sur l'avancée, puis en réalisant ensemble les données "communes" : réalisation du main.c, du makefile, etc..

Organisation du code : le code a été organisé comme la répartition du travail. Chaque module est dans un fichier distinct, qui a permis à ce que chacun puisse avancer indépendamment de l'autre (et au vu de ce projet, où la partie graphique peut techniquement être dissociée du reste, il était important d'organiser cela de cette façon pour ne pas pénaliser les autres.) 

Réutilisation notions de cours/implémentation : presque toutes les notions clées apprises en ces 3 trimestres de C ont été utilisé : allocation dynamique, utilisation de fichiers, MakeFile, Bibliothèques,reexploitation de SDL, etc. Toutes ces notions étaient non seulement nécessaires pour mener à bien un projet de ce type, mais ont aussi permis de gagner beaucoup de malléabilité (pas besoin de créer un catalogue de livre dans le code en dur puisqu'on peut importer directement un CSV par exemple)
Seules les dernières notions vues en cours, telles que les types génériques, n'ont pas étés implémentés (surtout par manque de temps et de compréhension totale de cette notion.)

Difficultés : les vraies difficultés ont été le temps assez limité pour mener un projet de cette ampleur, sachant qu'il s'agit de notre premier vrai projet en C, de façon à ce qu'il soit cohérent et fonctionnel. Certaines implémentations n'ont pas été réalisé entièrement comme souhaité initialement (comme le système de recommandation, qui aurait dû plus ressembler à une application telle que "Tinder", mais qui a vite été abandonnée au vu de la diffculté de conception (à la fois technique mais surtout fonctionnelle).
L'autre grande difficulté a été rencontrée par Thivien, pour la partie interface : n'ayant jamais pu en faire une, il a du lire beaucoup de documentation, voir des vidéos YouTube, se renseigner sur des forums, etc. Il a également fait le choix de privilégier GTK au début de ce projet, ce qui a été une mauvaise décision au vu de la difficulté, en un court laps de temps, d'apprendre a utiliser cette bibliothèque : il s'est rabattu, après le POC, sur SDL2, qui, même si cela lui aussi demander de beaucoup se renseigner, était beaucoup plus simple d'utilisation.
Enfin, beaucoup de problème de compilations ont étés rencontrés :  un examen complet du code par les 3 membres de l'équipe pour essayer de debbuger a été nécessaire pour qu'on se retrouve aujourd'hui avec une appli qui compile. Pour que chacun comprenne les fonctions des autres, nous avons choisi de nommer nos fonctions en français, malgré qu'il ne s'agisse pas de la pratique courante : cela a vraiment permis d'aider tout le monde a comprendre rapidement l'utilité de chacune des fonctionnalités.


Concordance : le projet a permis de (re)mobiliser les connaissances apprises en C, mais également celles apprises en mathématiques, IHM, et JS pour l'utilisation des CSV. Un cours d'UX/UI a un petit peu fait défaut à Thivien, qui s'est beaucoup posé de questions sur l'interface à produire.
Le projet a été apprécié des 3 étudiants, malgré quelques frustrations sur le manque de temps, qui a empêcher à la vision initiale d'entièrement se réaliser. Le projet a pu permettre de faire gagner beaucoup en expérience, et en gestion de projet. Arriver à un produit qui compile et qui fonctionne rend fier les étudiants.

