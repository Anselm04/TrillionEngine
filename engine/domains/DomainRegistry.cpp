#include "01_core_runtime/Domain.hpp"
#include "02_memory_management/Domain.hpp"
#include "03_jobs_concurrency_async/Domain.hpp"
#include "04_math_geometry_numerics/Domain.hpp"
#include "05_reflection_metadata_serialization/Domain.hpp"
#include "06_platform_abstraction/Domain.hpp"
#include "07_rendering_hardware_interface/Domain.hpp"
#include "08_render_graph_frame_orchestration/Domain.hpp"
#include "09_geometry_visibility_culling/Domain.hpp"
#include "10_texture_image_systems/Domain.hpp"
#include "11_shader_system/Domain.hpp"
#include "12_material_system/Domain.hpp"
#include "13_lighting_shadows_gi/Domain.hpp"
#include "14_post_processing_hdr_image_quality/Domain.hpp"
#include "15_vfx_particles_effects/Domain.hpp"
#include "16_asset_content_pipeline/Domain.hpp"
#include "17_dcc_tool_integrations/Domain.hpp"
#include "18_world_ecs_scene/Domain.hpp"
#include "19_large_world_streaming/Domain.hpp"
#include "20_terrain_vegetation_water/Domain.hpp"
#include "21_procedural_generation/Domain.hpp"
#include "22_physics/Domain.hpp"
#include "23_advanced_simulation/Domain.hpp"
#include "24_character_technology/Domain.hpp"
#include "25_vehicle_framework/Domain.hpp"
#include "26_animation_ik_motion_matching/Domain.hpp"
#include "27_facial_animation_performance_capture/Domain.hpp"
#include "28_camera_systems/Domain.hpp"
#include "29_cinematics_sequencer_virtual_production/Domain.hpp"
#include "30_audio/Domain.hpp"
#include "31_video_media/Domain.hpp"
#include "32_runtime_ui/Domain.hpp"
#include "33_localization/Domain.hpp"
#include "34_accessibility/Domain.hpp"
#include "35_ai_navigation/Domain.hpp"
#include "36_npc_agent_systems/Domain.hpp"
#include "37_gameplay_framework/Domain.hpp"
#include "38_visual_scripting/Domain.hpp"
#include "39_native_scripting_plugin_system/Domain.hpp"
#include "40_dialogue_narrative_quest_tools/Domain.hpp"
#include "41_networking/Domain.hpp"
#include "42_multiplayer_replication_prediction_rollback/Domain.hpp"
#include "43_replay_spectator_broadcast/Domain.hpp"
#include "44_persistence_saves_profiles/Domain.hpp"
#include "45_online_services/Domain.hpp"
#include "46_massive_persistent_worlds/Domain.hpp"
#include "47_liveops/Domain.hpp"
#include "48_economy_commerce_entitlements/Domain.hpp"
#include "49_social_community/Domain.hpp"
#include "50_ugc_creator_platform/Domain.hpp"
#include "51_modding_sdk/Domain.hpp"
#include "52_package_plugin_ecosystem/Domain.hpp"
#include "53_anti_cheat_integrity/Domain.hpp"
#include "54_security_engineering/Domain.hpp"
#include "55_privacy_compliance_safety/Domain.hpp"
#include "56_xr_vr_ar_spatial_computing/Domain.hpp"
#include "57_geospatial_gis_digital_twins/Domain.hpp"
#include "58_photogrammetry_lidar_scan_pipeline/Domain.hpp"
#include "59_ai_ml_runtime/Domain.hpp"
#include "60_advanced_rendering_research/Domain.hpp"
#include "61_neural_rendering_future_gpu_features/Domain.hpp"
#include "62_editor/Domain.hpp"
#include "63_editor_collaboration_multi_user_editing/Domain.hpp"
#include "64_source_control_integration/Domain.hpp"
#include "65_live_coding_hot_reload/Domain.hpp"
#include "66_build_system_toolchain/Domain.hpp"
#include "67_distributed_build_farm/Domain.hpp"
#include "68_asset_build_farm/Domain.hpp"
#include "69_packaging_deployment/Domain.hpp"
#include "70_launcher_updater/Domain.hpp"
#include "71_cloud_infrastructure/Domain.hpp"
#include "72_dedicated_server_orchestration/Domain.hpp"
#include "73_cloud_gaming_remote_rendering/Domain.hpp"
#include "74_telemetry_observability/Domain.hpp"
#include "75_crash_reporting_diagnostics/Domain.hpp"
#include "76_cpu_gpu_memory_network_profiling/Domain.hpp"
#include "77_automated_qa_playtest_bots/Domain.hpp"
#include "78_testing_certification/Domain.hpp"
#include "79_performance_scalability_hardware_profiles/Domain.hpp"
#include "80_benchmark_laboratory/Domain.hpp"
#include "81_developer_experience_cli/Domain.hpp"
#include "82_project_generator_templates/Domain.hpp"
#include "83_documentation_platform/Domain.hpp"
#include "84_engine_version_manager/Domain.hpp"
#include "85_migration_compatibility_tools/Domain.hpp"
#include "86_engine_distribution_sdk_packaging/Domain.hpp"
#include "87_developer_portal_marketplace/Domain.hpp"
#include "88_content_provenance_licensing_sbom/Domain.hpp"
#include "89_robotics_simulation_extensions/Domain.hpp"
#include "90_synthetic_data_ml_training_support/Domain.hpp"
#include "91_rideglobal_harness/Domain.hpp"
#include "92_appforge_harness/Domain.hpp"
#include "93_future_hardware_unknown_technology_extension_layer/Domain.hpp"
#include "DomainRegistry.hpp"

#include <array>

namespace trillion::domains {
namespace {

constexpr std::array<DomainDescriptor, 93> kDomains{{
    core_runtime::descriptor,
    memory_management::descriptor,
    jobs_concurrency_async::descriptor,
    math_geometry_numerics::descriptor,
    reflection_metadata_serialization::descriptor,
    platform_abstraction::descriptor,
    rendering_hardware_interface::descriptor,
    render_graph_frame_orchestration::descriptor,
    geometry_visibility_culling::descriptor,
    texture_image_systems::descriptor,
    shader_system::descriptor,
    material_system::descriptor,
    lighting_shadows_gi::descriptor,
    post_processing_hdr_image_quality::descriptor,
    vfx_particles_effects::descriptor,
    asset_content_pipeline::descriptor,
    dcc_tool_integrations::descriptor,
    world_ecs_scene::descriptor,
    large_world_streaming::descriptor,
    terrain_vegetation_water::descriptor,
    procedural_generation::descriptor,
    physics::descriptor,
    advanced_simulation::descriptor,
    character_technology::descriptor,
    vehicle_framework::descriptor,
    animation_ik_motion_matching::descriptor,
    facial_animation_performance_capture::descriptor,
    camera_systems::descriptor,
    cinematics_sequencer_virtual_production::descriptor,
    audio::descriptor,
    video_media::descriptor,
    runtime_ui::descriptor,
    localization::descriptor,
    accessibility::descriptor,
    ai_navigation::descriptor,
    npc_agent_systems::descriptor,
    gameplay_framework::descriptor,
    visual_scripting::descriptor,
    native_scripting_plugin_system::descriptor,
    dialogue_narrative_quest_tools::descriptor,
    networking::descriptor,
    multiplayer_replication_prediction_rollback::descriptor,
    replay_spectator_broadcast::descriptor,
    persistence_saves_profiles::descriptor,
    online_services::descriptor,
    massive_persistent_worlds::descriptor,
    liveops::descriptor,
    economy_commerce_entitlements::descriptor,
    social_community::descriptor,
    ugc_creator_platform::descriptor,
    modding_sdk::descriptor,
    package_plugin_ecosystem::descriptor,
    anti_cheat_integrity::descriptor,
    security_engineering::descriptor,
    privacy_compliance_safety::descriptor,
    xr_vr_ar_spatial_computing::descriptor,
    geospatial_gis_digital_twins::descriptor,
    photogrammetry_lidar_scan_pipeline::descriptor,
    ai_ml_runtime::descriptor,
    advanced_rendering_research::descriptor,
    neural_rendering_future_gpu_features::descriptor,
    editor::descriptor,
    editor_collaboration_multi_user_editing::descriptor,
    source_control_integration::descriptor,
    live_coding_hot_reload::descriptor,
    build_system_toolchain::descriptor,
    distributed_build_farm::descriptor,
    asset_build_farm::descriptor,
    packaging_deployment::descriptor,
    launcher_updater::descriptor,
    cloud_infrastructure::descriptor,
    dedicated_server_orchestration::descriptor,
    cloud_gaming_remote_rendering::descriptor,
    telemetry_observability::descriptor,
    crash_reporting_diagnostics::descriptor,
    cpu_gpu_memory_network_profiling::descriptor,
    automated_qa_playtest_bots::descriptor,
    testing_certification::descriptor,
    performance_scalability_hardware_profiles::descriptor,
    benchmark_laboratory::descriptor,
    developer_experience_cli::descriptor,
    project_generator_templates::descriptor,
    documentation_platform::descriptor,
    engine_version_manager::descriptor,
    migration_compatibility_tools::descriptor,
    engine_distribution_sdk_packaging::descriptor,
    developer_portal_marketplace::descriptor,
    content_provenance_licensing_sbom::descriptor,
    robotics_simulation_extensions::descriptor,
    synthetic_data_ml_training_support::descriptor,
    rideglobal_harness::descriptor,
    appforge_harness::descriptor,
    future_hardware_unknown_technology_extension_layer::descriptor
}};

static_assert(kDomains.size() == 93);

} // namespace

std::span<const DomainDescriptor> allDomains() noexcept {
    return kDomains;
}

const DomainDescriptor* findDomain(const std::uint16_t id) noexcept {
    for (const auto& domain : kDomains) {
        if (domain.id == id) {
            return &domain;
        }
    }
    return nullptr;
}

const DomainDescriptor* findDomain(const std::string_view slug) noexcept {
    for (const auto& domain : kDomains) {
        if (domain.slug == slug) {
            return &domain;
        }
    }
    return nullptr;
}

} // namespace trillion::domains
