export module helios.engine.factory:ViewportFactory;

import helios.ecs.entity.EntityWorld;
import :Viewport;


export namespace helios::engine::factory {

    template<typename TRenderHandles>
    class ViewportFactory {

        using EntityWorld = helios::ecs::entity::EntityWorld;

        using RenderTargetEntity = ecs::entity::Entity<ecs::entity::EntityManager<typename TRenderHandles::RenderTargetHandle>>;

        using ViewportHandle = typename TRenderHandles::ViewportHandle;

        EntityWorld& ecsWorld_;
    public:

        ViewportFactory(const ViewportFactory&) = delete;
        ViewportFactory& operator=(const ViewportFactory&) = delete;
        ViewportFactory(ViewportFactory&&) = delete;
        ViewportFactory& operator=(ViewportFactory&&) = delete;

        explicit ViewportFactory (EntityWorld& ecsWorld) : ecsWorld_(ecsWorld) {}

        Viewport<TRenderHandles> createViewport(const helios::math::vec4f rect) {
            auto entity = ecsWorld_.add<ViewportHandle>();
            entity.setActive(true);

            auto vp = Viewport<TRenderHandles>(entity);
            vp.setRect(rect);
            return vp;
        }


    };

}