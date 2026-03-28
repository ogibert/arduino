    // Programme d'arrosage automatique basé sur l'horaire et sur la mesure du taux d'humidité
    // L'heure doit etre mise à jour lors du téléchargement du code
    // l'heure de debut et de fin est à définir dans le code
    // Différences par rapport à la V1 :
    //   - Ajout d'un capteur d'humidité pour n'arroser que lorsque c'est nécessaire
    
    #include <Wire.h> // utilisé pour la communication avec le shield horloge
    #include <ds3231.h> // shield horloge
     
    struct ts heure; //déclaration variable heure
    const int heure_debut_arrosage=19; //heure de debut de l'arrosage
    const int heure_fin_arrosage=22; // heure de fin de l'arrosage
    const int min_debut_arrosage=0; // minute de début de l'arrosage
    const int min_fin_arrosage=0; // minute de fin de l'arrosage    
    const int PINrelay= 12; // sortie de commande du relais qui pilote l'electrovanne
    const int PINhumidite =A0;
    const int max_humidite=500; // valeur au dela de laquelle l'arrosage s'arrête - a ajuster en faisant un calibrage sur le terrain
    const int min_humidite=100; // valeur en deca de laquelle l'arrosage doit démarrer - a ajuster en faisant un calibrage sur le terrain
    
    void setup() {
      
      pinMode (PINrelay, OUTPUT); 
      // Initialisation du port Série
      Wire.begin();
      //initialisation du shield horloge
      DS3231_init(DS3231_INTCN);

      //Mise à l'heure initiale de l'horloge
      heure.hour=21;
      heure.min=50;
      heure.sec=0;
      heure.mday=6;
      heure.mon=05;
      heure.year=2018;
     
      DS3231_set(heure); // mise à l'heure de l'horloge
    }
     
    void loop() {
      
      boolean arrosage_encours=false ;
      boolean prev_status=false;
      int heuredebut;
      int heurefin;
      int heurecourante;
      int mesurehumidite;
      // 
      // Lecture de l'heure
      DS3231_get(&heure);
      
      //on sauvegarde l'ancien statut d'arrosage
      prev_status=arrosage_encours;
      
      // on détermine si on est dans une plage d'arrosage
      heurecourante = (heure.hour*60)+heure.min;
      heuredebut=(heure_debut_arrosage*60)+min_debut_arrosage;
      heurefin=(heure_fin_arrosage*60)+min_fin_arrosage;
      
      if (    heurecourante>= heuredebut and heurecourante<=heurefin)
        {   //On est en période d'arrosage
            arrosage_encours=true; // On est en période d'arrosage
         }
         else
         {
            arrosage_encours=false;
         }
         
         //On détermine si le flag arrosage en cours à changé de statut
         if (prev_status==arrosage_encours  )
              {
                //Pas de changement de statut, on ne fait rien
              }
        else
          { // Changement de statut
            //on arrête l'arrosage s'il était en cours, on le démarre s'il était éteint
            if (arrosage_encours==true)
                {
                  // mesure de l'humidité du sol
                  mesurehumidite=analogRead(PINhumidite);
                  if (mesurehumidite>max_humidite)
                    {
                    // sol suffisamment humide => On arrête l'arrosage
                    digitalWrite (PINrelay, LOW);
                    arrosage_encours=false;
                    }
                  else
                    {
                     if (mesurehumidite<min_humidite)
                        {
                        // sol en dessous du max d'humidité  
                        // démarrage du moteur
                        digitalWrite (PINrelay, HIGH);  
                          }
                      else
                      // on est en dessous du max mais au dessus du min donc on attend     
                    }
            else
                {
                // Arret du moteur
                digitalWrite (PINrelay, LOW); 
                }
           }
      delay(5000);
   }
