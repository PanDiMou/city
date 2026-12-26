#ifndef city_engine_hpp
#define city_engine_hpp

namespace engine {
    /// Paramètres de la fenêtre et de la boucle moteur.
    /// Renseignez tous les champs avant d’appeler run().
    struct engine_config {
        /// Titre de la fenêtre en UTF-8, terminé par '\0'. Par exemple, "City".
        /// engine_config ne copie que le pointeur.
        /// Il doit rester non nul et pointer vers une chaîne valide jusqu’au retour de run().
        const char* title {};
        /// Largeur initiale de la fenêtre, au minimum 1.
        int width {};
        /// Hauteur initiale de la fenêtre, au minimum 1.
        int height {};
        /// Fréquence cible de la boucle moteur en hertz (Hz), au minimum 1.
        int target_frequency {};
    };

    /// Ouvre la fenêtre et traite les événements jusqu’à sa fermeture.
    ///
    /// Appelez run() depuis le fil d’exécution principal, sans initialiser SDL.
    /// Laissez le moteur gérer seul SDL.
    /// Il l’initialise au démarrage et l’arrête avant le retour de run(), même en cas d’échec.
    ///
    /// Renvoie true si la fenêtre se ferme normalement.
    /// En cas d’erreur, écrit un message sur la sortie d’erreur standard et renvoie false.
    [[nodiscard]] bool run(const engine_config& engine_config);
}

#endif
