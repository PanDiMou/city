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

    /// Résultat transmis à la boucle du moteur après la lecture d’un événement.
    enum class window_event {
        /// Le moteur ignore cet événement et attend le suivant.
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

        /// Attend le prochain événement et indique si la boucle doit s’arrêter.
        /// Lève std::runtime_error si SDL ne parvient pas à lire l’événement.
        [[nodiscard]] window_event wait_event() const;

    private:
        class native_window;
        std::unique_ptr<const native_window> native_window_;
    };
}

#endif
