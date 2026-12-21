#ifndef city_sdl_context_hpp
#define city_sdl_context_hpp

namespace engine::platform {
    /// Gère la durée de vie de SDL pour toute l’application.
    ///
    /// Créez un seul contexte à la fois, sur le fil d’exécution principal.
    /// Détruisez-le sur ce même fil après avoir libéré toutes les ressources SDL,
    /// y compris la fenêtre.
    class sdl_context {
    public:
        /// Initialise le sous-système vidéo de SDL.
        /// En cas d’échec, arrête SDL et lève std::runtime_error.
        sdl_context();
        /// Arrête tous les sous-systèmes de SDL.
        ~sdl_context();

        /// Construction et affectation par copie interdites.
        /// Une seule instance doit assurer l’arrêt de SDL.
        sdl_context(const sdl_context&) = delete;
        sdl_context& operator=(const sdl_context&) = delete;
        /// Construction et affectation par déplacement interdites.
        /// Le contexte qui initialise SDL reste responsable de son arrêt.
        sdl_context(sdl_context&&) = delete;
        sdl_context& operator=(sdl_context&&) = delete;
    };
}

#endif
