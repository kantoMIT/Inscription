#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void formulaire ();
void trie (); 
void search ();

void choice ()
{
  int choix;
  do
  {
    printf ("======MENU PRINCIPAL====== \n");
    printf ("1.Inscrire un nouvel étudiant (formulaire)\n");
    printf ("2.Trier la liste des étudiants\n");
    printf ("3.Rechercher un étudiant\n");
    printf ("4.Quitter le programme\n");
    printf ("==================================\n");
    printf ("Entrez votre choix (1-4): \n");
    scanf ("%d", &choix);
    //traitement du choix
    switch (choix)
    {
      case 1:
        formulaire ();
        break; 
        
      case 2:
        trie ();
        break;
        
      case 3:
        search();
        break;
        
      case 4:
        printf ("Au revoir! \n");
        break;
        
      default://si le choix n'est compris entre 1-4, ce condition s'exécute par exemple l'user tape 5 or 5 n'est pas compris entre les choix 1-4
        printf ("Choix invalide, redéfinissez votre choix! \n");    
    }
  }
    
  while (choix != 4);
}

struct inscription 
{
  char nom[50];
  char prenom[50];
  char date[50];
  char adresse[50];
  char niveau[50];
};

void formulaire ()
{
  FILE *monfichier;
  monfichier = fopen ("inscrit.txt" , "a+");
  if (monfichier == NULL)
  {
    printf ("Erreur d'ouverture");
    exit (0);
  }
  int n = 1;
  char choix;
  struct inscription I;
  printf ("Veuillez compléter les informations vous concernant\n");
  
  while (1)
  {
    printf ("entrez votre nom complet:\n");
    scanf (" %[^\n]", I.nom);
    printf ("entrez votre prenom:\n");
    scanf (" %[^\n]", I.prenom);
    printf ("entrez votre date de naissance(jj/mm/aaaa):\n");
    scanf (" %s", I.date); // La date n'a pas besoin d'espace
    printf ("entrez votre adresse:\n");
    scanf (" %[^\n]", I.adresse);
    printf ("entrez votre niveau:\n");
    scanf (" %[^\n]", I.niveau);
    getchar(); //nettoie le mémoire tampon , c à d nettoie le résidu de la touche entrée après un scanf  
    
    //enregistrement et affichage dans le fichier
    fprintf (monfichier, "L'étudiant n°%d: %s, %s , %s, %s, %s\n", n, I.nom, I.prenom, I.date, I.adresse, I.niveau);
    
    printf ("\n Résumé des informations entrés \n");

    printf ("L'étudiant n°%d: %s, %s, %s, %s, %s\n",n , I.nom, I.prenom, I.date, I.adresse, I.niveau); 
    printf ("\nl'inscription de l'étudiant n°%d est enregistré avec succès, au revoir!\n" , n);
     printf ("________________________________________________\n");
     
     printf ("voulez-vous quitter O/N : ");
     scanf (" %c", &choix);
    if (choix == 'N')
    {
      break;// on quitte si l'utilisateur dit N
    }
      n++; //pour passer à l'étudiant suivant 
  }
    fclose (monfichier);
}


void trie ()
{
  FILE *monfichier;
  monfichier = fopen ("inscrit.txt", "r");
  if (monfichier == NULL)
  {
    printf ("Erreur d'ouverture");
    exit (0); 
  }
  
  struct inscription I[120];
  struct inscription temp;
  int n = 0;
  
  char ligne[512];
  while (fgets(ligne, sizeof(ligne), monfichier) != NULL)
  {
    if (sscanf (ligne, "L'étudiant n°%*d: %[^,], %[^,], %[^,], %[^,], %[^\n]", I[n].nom, I[n].prenom, I[n].date, I[n].adresse, I[n].niveau) == 5)
    {
      n++; 
    }
  }
  fclose (monfichier);
      
  // tri par nom 
  for (int i=0; i<n-1; i++)
  {
    for (int j=0; j<n-i-1; j++)
    {
      if (strcmp (I[j].nom, I[j+1].nom) > 0 )
      {
        temp = I[j]; 
        I[j] = I[j+1]; 
        I[j+1] = temp; 
      }
    }
  }
      
  // réécrire le fichier 
  monfichier = fopen ("inscrit.txt", "w");
  for (int i=0; i<n; i++)
  {
    fprintf (monfichier, "L'étudiant n°%d  %s, %s, %s, %s,  %s\n", i+1, I[i].nom, I[i].prenom, I[i].date, I[i].adresse, I[i].niveau);
    
  }
  fclose (monfichier);
  printf ("Le fichier trié par nom est éffectué avec succès\n");  
}

void search ()
{
  FILE *monfichier;
  monfichier = fopen ("inscrit.txt", "r");
  if (monfichier == NULL)
  {
    printf ("Erreur d'ouverture");
    exit (0);
  }
    struct inscription I;
    char recherche[120];
    int find=0, g;
    int n=0;
    char ligne[512];
    
    printf ("Entrez votre recherche (Nom, prenom, date, adresse, niveau) \n");
    scanf (" %[^\n]", recherche);
    /*printf ("Recherche en cours pour: '%s' \n", recherche);*/ 
 while (fgets(ligne, sizeof(ligne), monfichier) != NULL)
 {
   ligne [strcspn(ligne, "\r\n")] = 0;//nettoyage des retours à la ligne \n ou \r en fin de ligne lue
  
   if (sscanf(ligne, "L'étudiant n°%*d: %[^,], %[^,], %[^,], %[^,], %[^\n]", I.nom, I.prenom, I.date, I.adresse, I.niveau) == 5)// %*d ignore le numéro del'étudiant
   {
     /* printf ("[DEBUG] Lu en mémoire : Nom='%s' | Prenom='%s' | Date='%s' | Adresse='%s' | Niveau='%s' \n", I.nom, I.prenom, I.date, I.adresse, I.niveau);*/
      if (strcmp (I.nom , recherche) == 0 ||//on compare le texte recherché avec chaque champ dans le fichier
          strcmp (I.prenom , recherche) == 0 ||
          strcmp (I.date , recherche) == 0 ||
          strcmp (I.adresse , recherche) == 0 ||
          strcmp (I.niveau , recherche) == 0)
      {
        printf ("\n_____Etudiant trouvé_____\n");
        printf ("Nom: %s\n", I.nom);
        printf ("Prenom: %s\n", I.prenom);
        printf ("Date: %s\n", I.date);
        printf ("Adresse: %s\n", I.adresse);
        printf ("Niveau: %s\n", I.niveau);
        printf ("________________________________________");
        find = 1; //indique qu'il y a un etudiant trouvé
        break;
      }
   }
 }
 
  if (!find)
  {
    printf ("Aucun étudiant n'est trouvé avec votre recherche: '%s' \n", recherche);
  }
   fclose (monfichier);
   //vider le tampon pour le getchar final
   while ((g = getchar()) != '\n' && g != EOF);
   printf ("\nAppuyer sur entrée pour continuer...");
   getchar ();
}

int main ()
{
  choice ();
  formulaire ();
  trie ();
  search ();
  return (0);  
}
