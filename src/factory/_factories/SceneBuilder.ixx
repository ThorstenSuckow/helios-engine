export module helios.engine.factory:SceneBuilder;

import helios.ecs.entity.EntityWorld;
import :Scene;


export namespace helios::engine::factory {

    template<typename TRenderHandles>
    class SceneBuilder {

        using Scene = Scene<TRenderHandles>;
        using SceneHandle = typename TRenderHandles::SceneHandle;
        using EntityWorld = helios::ecs::entity::EntityWorld;


        EntityWorld& ecsWorld_;

        Scene scene_;

    public:

        SceneBuilder(const SceneBuilder&) = delete;
        SceneBuilder& operator=(const SceneBuilder&) = delete;
        SceneBuilder(SceneBuilder&&) = delete;
        SceneBuilder& operator=(SceneBuilder&&) = delete;

        explicit SceneBuilder (EntityWorld& ecsWorld, Scene* scene = nullptr)
            : ecsWorld_(ecsWorld), scene_(Scene::init(ecsWorld.add<SceneHandle>())) {
            if (scene) {
                *scene = scene_;
            }
        }


        Scene done() {
            return scene_;
        }


    };

}