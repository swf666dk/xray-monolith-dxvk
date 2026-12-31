# Direct3D 11 renderer (R4) running through DXVK Native on Vulkan (Linux)
set(XR_DXVK_ROOT "/tmp/dxvk-install" CACHE PATH "Prefix with DXVK Native libraries and headers")
set(XR_VKD3D_ROOT "/tmp/vkd3d-install" CACHE PATH "Prefix with vkd3d libraries and headers")

set(XRRENDERDXVK_SRCS
    "${CMAKE_CURRENT_SOURCE_DIR}/dxvk_d3dx.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/dxvk_upscaler_stubs.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/dxvk_stubs.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/dxvk_imgui_impl.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderDX10/3DFluid/dx103DFluidBlenders.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderDX10/3DFluid/dx103DFluidData.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderDX10/3DFluid/dx103DFluidEmitters.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderDX10/3DFluid/dx103DFluidGrid.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderDX10/3DFluid/dx103DFluidManager.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderDX10/3DFluid/dx103DFluidObstacles.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderDX10/3DFluid/dx103DFluidRenderer.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderDX10/3DFluid/dx103DFluidVolume.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderDX10/Blender_Recorder_R3.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderDX10/DX10 Rain/dx10RainBlender.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderDX10/dx10BufferUtils.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderDX10/dx10ConstantBuffer.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderDX10/dx10DetailManager_VS.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderDX10/dx10HW.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderDX10/dx10ResourceManager_Resources.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderDX10/dx10ResourceManager_Scripting.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderDX10/dx10r_constants.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderDX10/dx10r_constants_cache.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderDX10/dx10SH_RT.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderDX10/dx10SH_Texture.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderDX10/dx10StateUtils.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderDX10/dx10Texture.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderDX10/dx10TextureUtils.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderDX10/MSAA/dx10MSAABlender.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderDX10/StateManager/dx10SamplerStateCache.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderDX10/StateManager/dx10ShaderResourceStateCache.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderDX10/StateManager/dx10State.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderDX10/StateManager/dx10StateCache.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderDX10/StateManager/dx10StateManager.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/Animation.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/blenders/Blender.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/blenders/Blender_Palette.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/blenders/Blender_Recorder.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/Blender_BmmD.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/Blender_detail_still.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/Blender_Editor_Selection.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/Blender_Editor_Wire.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/Blender_Lm(EbB).cpp"
    "${XR_SRC_DIR}/Layers/xrRender/Blender_Model_EbB.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/Blender_Particle.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/Blender_Recorder_R2.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/Blender_Recorder_StandartBinding.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/Blender_Screen_SET.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/Blender_tree.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/CHudInitializer.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/ColorMapManager.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/D3DUtils.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/Debug/dxPixEventWrapper.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/DetailManager.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/DetailManager_CACHE.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/DetailManager_Decompress.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/DetailManager_VS.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/DetailModel.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/du_box.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/du_cone.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/du_cylinder.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/du_sphere.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/du_sphere_part.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/dxApplicationRender.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/dxConsoleRender.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/dxDebugRender.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/dxEnvironmentRender.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/dxFontRender.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/dxImGuiRender.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/dxLensFlareRender.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/dxObjectSpaceRender.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/dxParticleCustom.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/dxRainRender.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/dxRenderDeviceRender.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/dxRenderDeviceRender_bus.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/dxRenderFactory.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/dxStatGraphRender.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/dxStatsRender.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/dxThunderboltDescRender.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/dxThunderboltRender.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/dxUIRender.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/dxUISequenceVideoItem.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/dxUIShader.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/dxWallMarkArray.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/ETextureParams.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/FBasicVisual.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/FHierrarhyVisual.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/FLOD.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/FProgressive.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/FSkinned.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/FTreeVisual.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/FVisual.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/gifPlayer.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/HOM.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/HWCaps.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/light.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/lights_render.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/LightTrack.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/Light_DB.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/Light_Package.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/light_vis.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/ModelPool.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/NvTriStrip.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/NvTriStripObjects.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/occRasterizer.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/occRasterizer_core.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/ParticleEffect.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/ParticleEffectActions.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/ParticleEffectDef.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/ParticleGroup.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/PSLibrary.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/r2_blenders.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/R_sun.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/R_sun_support.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/rendertarget_phase_blur.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/rendertarget_phase_dof.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/rendertarget_phase_lut.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/rendertarget_phase_nightvision.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/rendertarget_phase_gasmask_drops.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/rendertarget_phase_gasmask_dudv.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/rendertarget_phase_pp_bloom.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/rendertarget_phase_smaa.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/rendertarget_phase_bus.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/rendertarget_phase_sunshafts.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/ResourceManager.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/ResourceManager_Loader.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/ResourceManager_Reset.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/R_Backend.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/R_Backend_DBG.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/R_Backend_hemi.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/R_Backend_Runtime.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/R_Backend_tree.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/R_Backend_xform.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/R_calculate.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/r_constants.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/R_DStreams.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/r__dsgraph_build.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/r__dsgraph_manager.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/r__dsgraph_render.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/r__dsgraph_render_lods.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/r__occlusion.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/r__pixel_calculator.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/r__screenshot.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/r__sector.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/r__sector_detect.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/Shader.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/SH_Atomic.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/SH_Constant.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/SH_Matrix.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/SkeletonAnimated.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/SkeletonCustom.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/SkeletonRigid.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/SkeletonX.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/stats_manager.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/TextureDescrManager.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/tga.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/tss_def.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/uber_deffer.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/Utils/dxHashHelper.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/VertexCache.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/WallmarksEngine.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/xrRender_console.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/xrStripify.cpp"
    "${XR_SRC_DIR}/Layers/xrRender/xr_effgamma.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/blender_bloom_build.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/blender_blur.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/blender_combine.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/blender_deffer_aref.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/blender_deffer_flat.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/blender_deffer_model.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/blender_dof.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/blender_hdr10_bloom.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/blender_hdr10_lens_flare.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/blender_lut.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/blender_nightvision.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/blender_gasmask_drops.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/blender_gasmask_dudv.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/blender_light_direct.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/blender_light_mask.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/blender_light_occq.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/blender_light_point.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/blender_light_reflected.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/blender_light_spot.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/blender_luminance.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/blender_pp_bloom.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/blender_smaa.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/blender_ssao.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/blender_ss_sunshafts.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/ComputeShader.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/CSCompiler.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/dx11HDAOCSBlender.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/dx11MinMaxSMBlender.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/light_GI.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/r2_test_hw.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/r4.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/TextureBudget.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/r4_loader.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/r4_rendertarget.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/r4_rendertarget_accum_direct.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/r4_rendertarget_accum_omnipart_geom.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/r4_rendertarget_accum_point.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/r4_rendertarget_accum_point_geom.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/r4_rendertarget_accum_reflected.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/r4_rendertarget_accum_spot.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/r4_rendertarget_accum_spot_geom.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/r4_rendertarget_create_minmaxSM.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/r4_rendertarget_draw_rain.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/r4_rendertarget_draw_volume.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/r4_rendertarget_enable_scissor.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/r4_rendertarget_mark_msaa_edges.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/r4_rendertarget_phase_accumulator.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/r4_rendertarget_phase_bloom.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/r4_rendertarget_phase_combine.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/r4_rendertarget_phase_hdao.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/r4_rendertarget_phase_hdr10_bloom.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/r4_rendertarget_phase_hdr10_lens_flare.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/r4_rendertarget_phase_luminance.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/r4_rendertarget_phase_occq.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/r4_rendertarget_phase_PP.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/r4_rendertarget_phase_rain.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/r4_rendertarget_phase_scene.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/r4_rendertarget_phase_smap_D.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/r4_rendertarget_phase_smap_S.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/r4_rendertarget_phase_ssao.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/r4_rendertarget_phase_ssfx.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/r4_R_rain.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/r4_R_render.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/R_Backend_LOD.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderDX10/dx10EventWrapper.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderDX10/dx10GpuTimeline.cpp"
    "${XR_SRC_DIR}/Layers/xrRenderPC_R4/xrRender_R4.cpp"
)

add_library(xrRenderDXVK STATIC ${XRRENDERDXVK_SRCS})

# PRIVATE include order is significant: our D3DX shims first, then the real
# DirectX headers (d3d9/d3dx9/d3d11/dxgi/d3dcompiler), then the Linux Win32
# compatibility headers, then the DXVK oa/idl stubs used by WIDL headers.
target_include_directories(xrRenderDXVK PRIVATE
    ${XR_SRC_DIR}/Layers/xrRenderPC_R4
    ${CMAKE_CURRENT_SOURCE_DIR}/compat_include
    ${XR_DXVK_ROOT}/include/native/directx
    ${XR_PLATFORM_DIR}/compat_include
    ${XR_DXVK_ROOT}/include/native/windows
    ${XR_PLATFORM_DIR}
    ${XR_SRC_DIR}
    ${XR_SRC_DIR}/Include
    ${XR_SRC_DIR}/Include/xrAPI
    ${XR_SRC_DIR}/xrCore
    ${XR_SRC_DIR}/xrEngine
    ${XR_SRC_DIR}/xrCDB
    ${XR_SRC_DIR}/xrSound
    ${XR_SRC_DIR}/Layers/xrRender
    ${XR_SRC_DIR}/Layers/xrRenderPC_R4
    ${XR_SRC_DIR}/Layers/xrRenderDX10
    ${SDL2_INCLUDE_DIRS}
    "${XR_SRC_DIR}/3rd party"
    "${XR_SRC_DIR}/3rd party/luabind"
    "${XR_SRC_DIR}/3rd party/luajit-2/src"
    "${XR_SRC_DIR}/3rd party/imgui"
    "${XR_SRC_DIR}/3rd party/implot"
    "${XR_SRC_DIR}/3rd party/giflib"
    "${XR_SRC_DIR}/3rd party/OpenAL-new/include"
    "${XR_SRC_DIR}/3rd party/icu/include"
    ${XR_SRC_DIR}/../sdk/include
    ${XR_SRC_DIR}/../sdk/include/ogg
    ${XR_SRC_DIR}/../sdk/include/theora
    ${XR_SRC_DIR}/../sdk/include/vorbis
    ${XR_SRC_DIR}/../sdk/include/jpeg
    ${XR_SRC_DIR}/../sdk/include/dxsdk
)

target_include_directories(xrRenderDXVK PUBLIC
    ${XR_PLATFORM_DIR}/compat_include
    ${XR_PLATFORM_DIR}
    ${XR_SRC_DIR}
    ${XR_SRC_DIR}/Include
    ${XR_SRC_DIR}/Include/xrAPI
    ${XR_SRC_DIR}/xrCore
    ${XR_SRC_DIR}/xrEngine
    ${XR_SRC_DIR}/xrCDB
    ${XR_SRC_DIR}/xrSound
    ${XR_SRC_DIR}/Layers/xrRender
    ${XR_SRC_DIR}/Layers/xrRenderPC_R4
)

target_compile_definitions(xrRenderDXVK PUBLIC
    _MT
    PURE_ALLOC
    _M_AMD64=1
    ENGINE_BUILD
    STATIC_RENDERER_R4
    AL_LIBTYPE_STATIC
    XRAPI_EXPORTS
    ENGINE_API=
    ECORE_API=
    DLL_API=
)
target_compile_definitions(xrRenderDXVK PRIVATE
    USE_DX11
    COM_NO_WINDOWS_H
)
target_compile_options(xrRenderDXVK PRIVATE -fms-extensions)

target_link_directories(xrRenderDXVK PUBLIC
    ${XR_DXVK_ROOT}/lib
    ${XR_VKD3D_ROOT}/lib
)
target_link_libraries(xrRenderDXVK PUBLIC
    xrEngine xrCore xrCDB xrSound xrParticles
    ${SDL2_LIBRARIES}
    dxvk_d3d11 dxvk_dxgi vkd3d-utils
)
