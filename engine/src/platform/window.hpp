#ifndef city_window_hpp
#define city_window_hpp

#include <memory>

namespace engine::platform {
    /// Dimensions demandées à la création de la fenêtre.
    /// La largeur et la hauteur doivent chacune valoir au moins 1.
    struct window_size {
        int width {};
        int height {};
    };

    /// Résultat de la lecture non bloquante d’un événement.
    enum class window_event {
        /// Aucun événement disponible dans la file.
        none,
        /// Un événement a été lu, mais ne nécessite aucune action.
        ignored,
        /// L’événement demande de fermer cette fenêtre ou de quitter l’application.
        close_requested
    };

    /// Gère la fenêtre native de l’application.
    ///
    /// Créez, utilisez et détruisez la fenêtre sur le fil d’exécution principal.
    /// Créez le contexte SDL avant la fenêtre et détruisez-le après elle.
    class window {
    public:
        /// Crée une fenêtre dont le titre est une chaîne UTF-8 terminée par '\0'.
        ///
        /// Lève std::invalid_argument si title est nul ou si une dimension est inférieure à 1.
        /// Lève std::runtime_error si SDL ne peut pas créer
        /// la fenêtre ou fournir son identifiant.
        window(const char* title, window_size size);
        /// Détruit la fenêtre native sans arrêter SDL.
        ~window();

        /// Construction et affectation par copie interdites.
        /// Une seule instance doit posséder la fenêtre native.
        window(const window&) = delete;
        window& operator=(const window&) = delete;
        /// Construction et affectation par déplacement interdites.
        /// La fenêtre reste attachée à son propriétaire initial.
        window(window&&) = delete;
        window& operator=(window&&) = delete;

        /// Récupère le prochain événement sans attendre son arrivée.
        /// Renvoie window_event::none si la file est vide.
        /// Appelez cette méthode sur le fil d’exécution principal.
        [[nodiscard]] window_event poll_event() const;

    private:
        class native_window;
        std::unique_ptr<const native_window> native_window_;
    };
}

#endif
