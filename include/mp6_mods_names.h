/* Names this fork's code (mp4/, mp7/, src/mp4/ and the custom boards) uses that the decomp no
 * longer carries. An addition to mp6_decomp_names.h, in the same form: a renamed symbol maps to
 * the decomp's current name for the same address, and a removed constant or macro keeps its old
 * definition (decomp 8d1bfae). Everything is guarded, so a layer header can still have its own. */
#ifndef MP6_MODS_NAMES_H
#define MP6_MODS_NAMES_H

/* renamed functions and data */
#ifndef BGColor
#define BGColor lbl_802C01C2
#endif
#ifndef CRot
#define CRot lbl_80266A40
#endif
#ifndef CRotM
#define CRotM lbl_80266A58
#endif
#ifndef CZoom
#define CZoom lbl_802C028C
#endif
#ifndef CZoomM
#define CZoomM lbl_80266BD8
#endif
#ifndef CenterM
#define CenterM lbl_80266B18
#endif
#ifndef CharAttrGet
#define CharAttrGet fn_80062094
#endif
#ifndef CharClose
#define CharClose fn_8005702C
#endif
#ifndef CharDataClose
#define CharDataClose fn_800567D8
#endif
#ifndef CharEffectCoinGlowCreate
#define CharEffectCoinGlowCreate fn_8005D5A0
#endif
#ifndef CharEffectHitCreate
#define CharEffectHitCreate fn_8005D864
#endif
#ifndef CharEffectLayerSet
#define CharEffectLayerSet fn_8005DDEC
#endif
#ifndef CharEffectShoeHitCreate
#define CharEffectShoeHitCreate fn_8005DB3C
#endif
#ifndef CharEffectSmokeCreate
#define CharEffectSmokeCreate fn_8005D404
#endif
#ifndef CharEffectSmokeCreateScale
#define CharEffectSmokeCreateScale fn_8005CF90
#endif
#ifndef CharModelAttrReset
#define CharModelAttrReset fn_8005C47C
#endif
#ifndef CharModelAttrSet
#define CharModelAttrSet fn_8005C430
#endif
#ifndef CharModelCryCreate
#define CharModelCryCreate fn_80060B10
#endif
#ifndef CharModelDataClose
#define CharModelDataClose fn_8005B7BC
#endif
#ifndef CharModelEyeBmpGet
#define CharModelEyeBmpGet fn_8005C074
#endif
#ifndef CharModelHeightGet
#define CharModelHeightGet fn_8005C4C8
#endif
#ifndef CharModelHitCreate
#define CharModelHitCreate fn_8005D738
#endif
#ifndef CharModelHookDustCreate
#define CharModelHookDustCreate fn_8005C7A4
#endif
#ifndef CharModelItemHookGet
#define CharModelItemHookGet fn_8005C0F0
#endif
#ifndef CharModelLandDustCreate
#define CharModelLandDustCreate fn_8005F968
#endif
#ifndef CharModelLandDustCreateStep
#define CharModelLandDustCreateStep fn_8005FC84
#endif
#ifndef CharModelMotListCreate
#define CharModelMotListCreate fn_8005C4E4
#endif
#ifndef CharModelShoeHitCreate
#define CharModelShoeHitCreate fn_8005DA5C
#endif
#ifndef CharModelStepSet
#define CharModelStepSet fn_8005F77C
#endif
#ifndef CharModelVoiceFlagSet
#define CharModelVoiceFlagSet fn_8005DFC0
#endif
#ifndef CharModelVoicePanAutoSet
#define CharModelVoicePanAutoSet fn_8005DF74
#endif
#ifndef CharModelVoicePanSet
#define CharModelVoicePanSet fn_80060F14
#endif
#ifndef CharModelVoiceVolSet
#define CharModelVoiceVolSet fn_80060F40
#endif
#ifndef CharMotionAMemPGet
#define CharMotionAMemPGet fn_80056598
#endif
#ifndef CharMotionClose
#define CharMotionClose fn_80056754
#endif
#ifndef CharMotionDataClose
#define CharMotionDataClose fn_8005B4BC
#endif
#ifndef CharMotionEndCheck
#define CharMotionEndCheck fn_8005C240
#endif
#ifndef CharMotionInit
#define CharMotionInit fn_800565B4
#endif
#ifndef CharMotionKill
#define CharMotionKill fn_8005B420
#endif
#ifndef CharMotionMaxTimeGet
#define CharMotionMaxTimeGet fn_8005C1FC
#endif
#ifndef CharMotionNoSet
#define CharMotionNoSet fn_8005B398
#endif
#ifndef CharMotionSet
#define CharMotionSet fn_8005BE80
#endif
#ifndef CharMotionShiftIDGet
#define CharMotionShiftIDGet fn_8005C284
#endif
#ifndef CharMotionShiftSet
#define CharMotionShiftSet fn_8005C2C8
#endif
#ifndef CharMotionShiftTimeGet
#define CharMotionShiftTimeGet fn_8005C34C
#endif
#ifndef CharMotionSpeedSet
#define CharMotionSpeedSet fn_8005C390
#endif
#ifndef CharMotionTimeGet
#define CharMotionTimeGet fn_8005C1B8
#endif
#ifndef CharMotionTimeSet
#define CharMotionTimeSet fn_8005C16C
#endif
#ifndef CharMotionUpdateSet
#define CharMotionUpdateSet fn_8005E070
#endif
#ifndef CharMotionVoiceOnSet
#define CharMotionVoiceOnSet fn_8005DEB0
#endif
#ifndef CharNpcDustSet
#define CharNpcDustSet fn_8005E128
#endif
#ifndef ColAttrParamGet
#define ColAttrParamGet fn_8007D618
#endif
#ifndef ColAttrParamSet
#define ColAttrParamSet fn_8007D550
#endif
#ifndef ColBodyExec
#define ColBodyExec fn_8007DDB8
#endif
#ifndef ColBodyGet
#define ColBodyGet fn_8007BAB8
#endif
#ifndef ColBodyGetSafe
#define ColBodyGetSafe fn_8007D8E0
#endif
#ifndef ColBodyParamSet
#define ColBodyParamSet fn_8007D84C
#endif
#ifndef ColBodyPosGet
#define ColBodyPosGet fn_8007D7B4
#endif
#ifndef ColBodyPosSet
#define ColBodyPosSet fn_8007D6E0
#endif
#ifndef ColDirtyClear
#define ColDirtyClear fn_8007D534
#endif
#ifndef ColMapClear
#define ColMapClear fn_8007BAD0
#endif
#ifndef ColMapKill
#define ColMapKill fn_8007D2C0
#endif
#ifndef ColMapMaskSet
#define ColMapMaskSet fn_8007D118
#endif
#ifndef ColMapPolyGet
#define ColMapPolyGet fn_8007D91C
#endif
#ifndef GWBankFlagGet
#define GWBankFlagGet fn_8003D2F0
#endif
#ifndef GWBankFlagReset
#define GWBankFlagReset fn_8003D2B4
#endif
#ifndef GWBankFlagSet
#define GWBankFlagSet fn_8003D27C
#endif
#ifndef GWBankStarAdd
#define GWBankStarAdd fn_8003D174
#endif
#ifndef GWBankStarAwardGet
#define GWBankStarAwardGet fn_8003D258
#endif
#ifndef GWBankStarAwardReset
#define GWBankStarAwardReset fn_8003D268
#endif
#ifndef GWBankStarGet
#define GWBankStarGet fn_8003D248
#endif
#ifndef GWBankStarSub
#define GWBankStarSub fn_8003D200
#endif
#ifndef GWBoardMaxCoinGet
#define GWBoardMaxCoinGet fn_8003CB74
#endif
#ifndef GWBoardMaxCoinSet
#define GWBoardMaxCoinSet fn_8003CB4C
#endif
#ifndef GWBoardMaxStarGet
#define GWBoardMaxStarGet fn_8003CB28
#endif
#ifndef GWBoardMaxStarSet
#define GWBoardMaxStarSet fn_8003CB00
#endif
#ifndef GWBoardPlayNumAdd
#define GWBoardPlayNumAdd fn_8003CAA4
#endif
#ifndef GWBoardPlayNumGet
#define GWBoardPlayNumGet fn_8003CAE8
#endif
#ifndef GWBoardPlayNumSet
#define GWBoardPlayNumSet fn_8003CA78
#endif
#ifndef GWCharColorGet
#define GWCharColorGet fn_8003C878
#endif
#ifndef GWCharPlayNumGet
#define GWCharPlayNumGet fn_8003CBFC
#endif
#ifndef GWCharPlayNumInc
#define GWCharPlayNumInc fn_8003CB98
#endif
#ifndef GWCharPlayNumSet
#define GWCharPlayNumSet fn_8003CC1C
#endif
#ifndef GWComKeyDelayGet
#define GWComKeyDelayGet fn_8003C7C0
#endif
#ifndef GWCommonInit
#define GWCommonInit fn_8003C2DC
#endif
#ifndef GWInit
#define GWInit fn_8003C0E8
#endif
#ifndef GWMgPlayNumAdd
#define GWMgPlayNumAdd fn_8003D3B0
#endif
#ifndef GWMgPlayNumGet
#define GWMgPlayNumGet fn_8003D3A8
#endif
#ifndef GWMgPlayNumSet
#define GWMgPlayNumSet fn_8003D3A0
#endif
#ifndef GWMgUnlockGet
#define GWMgUnlockGet fn_8003CC40
#endif
#ifndef GWMgUnlockSet
#define GWMgUnlockSet fn_8003CCAC
#endif
#ifndef GWMikeActRecordGet
#define GWMikeActRecordGet fn_8003D420
#endif
#ifndef GWMikeActRecordSet
#define GWMikeActRecordSet fn_8003D404
#endif
#ifndef GWMiracleBookFlagGet
#define GWMiracleBookFlagGet fn_8003D364
#endif
#ifndef GWMiracleBookFlagSet
#define GWMiracleBookFlagSet fn_8003D32C
#endif
#ifndef GWPlayerCoinAdd
#define GWPlayerCoinAdd fn_8003CDDC
#endif
#ifndef GWPlayerCoinGet
#define GWPlayerCoinGet fn_8003CD14
#endif
#ifndef GWPlayerCoinSet
#define GWPlayerCoinSet fn_8003CD2C
#endif
#ifndef GWPlayerStarAdd
#define GWPlayerStarAdd fn_8003CF18
#endif
#ifndef GWPlayerStarSet
#define GWPlayerStarSet fn_8003CEAC
#endif
#ifndef GWRecordGet
#define GWRecordGet fn_8003C860
#endif
#ifndef GWRecordSet
#define GWRecordSet fn_8003C80C
#endif
#ifndef GWSingleDataInit
#define GWSingleDataInit fn_8003D028
#endif
#ifndef GWSingleMgFlagGet
#define GWSingleMgFlagGet fn_8003D12C
#endif
#ifndef GWSingleMgFlagSet
#define GWSingleMgFlagSet fn_8003D0E4
#endif
#ifndef GWSingleMgRecordNumGet
#define GWSingleMgRecordNumGet fn_8003D44C
#endif
#ifndef GWSingleMgRecordNumSet
#define GWSingleMgRecordNumSet fn_8003D454
#endif
#ifndef GWSingleMgWinNumGet
#define GWSingleMgWinNumGet fn_8003D43C
#endif
#ifndef GWSingleMgWinNumSet
#define GWSingleMgWinNumSet fn_8003D444
#endif
#ifndef GWSinglePrizeFlagGet
#define GWSinglePrizeFlagGet fn_8003CFF4
#endif
#ifndef GWSinglePrizeFlagSet
#define GWSinglePrizeFlagSet fn_8003CFC4
#endif
#ifndef GWSinglePrizeSaveFlagGet
#define GWSinglePrizeSaveFlagGet fn_8003D0A8
#endif
#ifndef GWSinglePrizeSaveFlagSet
#define GWSinglePrizeSaveFlagSet fn_8003D070
#endif
#ifndef GetObjTRXPtr
#define GetObjTRXPtr fn_8002F114
#endif
#ifndef GwCommonOrig
#define GwCommonOrig lbl_80266400
#endif
#ifndef GwLanguage
#define GwLanguage lbl_802BF788
#endif
#ifndef GwLanguageSave
#define GwLanguageSave lbl_802BF78A
#endif
#ifndef GwMgDecaScore
#define GwMgDecaScore lbl_802669DC
#endif
#ifndef GwMgNightF
#define GwMgNightF lbl_802C0278
#endif
#ifndef GwSingleMgFlag
#define GwSingleMgFlag lbl_802669D0
#endif
#ifndef GwSinglePrizeFlag
#define GwSinglePrizeFlag lbl_802C0280
#endif
#ifndef Hu3DAllKill
#define Hu3DAllKill fn_80025630
#endif
#ifndef Hu3DAmbColB
#define Hu3DAmbColB lbl_802C0188
#endif
#ifndef Hu3DAmbColG
#define Hu3DAmbColG lbl_802C018C
#endif
#ifndef Hu3DAmbColR
#define Hu3DAmbColR lbl_802C0190
#endif
#ifndef Hu3DAnimAllKill
#define Hu3DAnimAllKill fn_80031260
#endif
#ifndef Hu3DAnimModelKill
#define Hu3DAnimModelKill fn_8003111C
#endif
#ifndef Hu3DCameraBit
#define Hu3DCameraBit lbl_802C01A4
#endif
#ifndef Hu3DCameraMotionOff
#define Hu3DCameraMotionOff fn_8002858C
#endif
#ifndef Hu3DCameraMotionOn
#define Hu3DCameraMotionOn fn_80028478
#endif
#ifndef Hu3DCameraMotionStart
#define Hu3DCameraMotionStart fn_800284C8
#endif
#ifndef Hu3DCameraMtxXPose
#define Hu3DCameraMtxXPose lbl_80261424
#endif
#ifndef Hu3DCameraPerspectiveGet
#define Hu3DCameraPerspectiveGet fn_80027D8C
#endif
#ifndef Hu3DCameraPosGet
#define Hu3DCameraPosGet fn_80027CD0
#endif
#ifndef Hu3DDrawInit
#define Hu3DDrawInit fn_80017AF8
#endif
#ifndef Hu3DGLightCreateV
#define Hu3DGLightCreateV fn_800286D0
#endif
#ifndef Hu3DGLightParamGet
#define Hu3DGLightParamGet fn_800297D4
#endif
#ifndef Hu3DGLightPosAngleSet
#define Hu3DGLightPosAngleSet fn_800290F4
#endif
#ifndef Hu3DInit
#define Hu3DInit fn_800249F8
#endif
#ifndef Hu3DLLightColorSet
#define Hu3DLLightColorSet fn_80028E48
#endif
#ifndef Hu3DLLightCreateV
#define Hu3DLLightCreateV fn_800288B4
#endif
#ifndef Hu3DLLightInfinitytSet
#define Hu3DLLightInfinitytSet fn_80028B58
#endif
#ifndef Hu3DLLightKill
#define Hu3DLLightKill fn_80028CB8
#endif
#ifndef Hu3DLLightParamGet
#define Hu3DLLightParamGet fn_80029758
#endif
#ifndef Hu3DLLightPointSet
#define Hu3DLLightPointSet fn_80028C1C
#endif
#ifndef Hu3DLLightPosAimSet
#define Hu3DLLightPosAimSet fn_800295A0
#endif
#ifndef Hu3DLLightPosAimSetV
#define Hu3DLLightPosAimSetV fn_80029434
#endif
#ifndef Hu3DLLightPosAngleSet
#define Hu3DLLightPosAngleSet fn_80029240
#endif
#ifndef Hu3DLLightPosSet
#define Hu3DLLightPosSet fn_8002903C
#endif
#ifndef Hu3DLLightPosSetV
#define Hu3DLLightPosSetV fn_80028F14
#endif
#ifndef Hu3DLLightSpotSet
#define Hu3DLLightSpotSet fn_80028AA8
#endif
#ifndef Hu3DLLightStaticSet
#define Hu3DLLightStaticSet fn_800296E0
#endif
#ifndef Hu3DLayerHookReset
#define Hu3DLayerHookReset fn_80025980
#endif
#ifndef Hu3DLayerHookSet
#define Hu3DLayerHookSet fn_80025918
#endif
#ifndef Hu3DLighInit
#define Hu3DLighInit fn_800285BC
#endif
#ifndef Hu3DLightAllKill
#define Hu3DLightAllKill fn_80028D70
#endif
#ifndef Hu3DLightSet
#define Hu3DLightSet fn_80029E8C
#endif
#ifndef Hu3DLocalLight
#define Hu3DLocalLight lbl_80261674
#endif
#ifndef Hu3DMallocNo
#define Hu3DMallocNo lbl_802C01A0
#endif
#ifndef Hu3DMatLightSet
#define Hu3DMatLightSet fn_8001CDF0
#endif
#ifndef Hu3DMipMapSet
#define Hu3DMipMapSet fn_8002BAF8
#endif
#ifndef Hu3DModelAllKill
#define Hu3DModelAllKill fn_80026648
#endif
#ifndef Hu3DModelAmbSet
#define Hu3DModelAmbSet fn_800273EC
#endif
#ifndef Hu3DModelAttrGet
#define Hu3DModelAttrGet fn_80026A90
#endif
#ifndef Hu3DModelCameraCreate
#define Hu3DModelCameraCreate fn_800283F4
#endif
#ifndef Hu3DModelCameraInfoSet
#define Hu3DModelCameraInfoSet fn_8002803C
#endif
#ifndef Hu3DModelClusterAttrReset
#define Hu3DModelClusterAttrReset fn_80026B24
#endif
#ifndef Hu3DModelClusterAttrSet
#define Hu3DModelClusterAttrSet fn_80026AE4
#endif
#ifndef Hu3DModelDebug
#define Hu3DModelDebug fn_8002C31C
#endif
#ifndef Hu3DModelDieCreate
#define Hu3DModelDieCreate fn_80036DF8
#endif
#ifndef Hu3DModelDieKill
#define Hu3DModelDieKill fn_80036F80
#endif
#ifndef Hu3DModelHiliteMapSet
#define Hu3DModelHiliteMapSet fn_80026DB0
#endif
#ifndef Hu3DModelHiliteTypeSet
#define Hu3DModelHiliteTypeSet fn_8002771C
#endif
#ifndef Hu3DModelHookObjReset
#define Hu3DModelHookObjReset fn_800275B4
#endif
#ifndef Hu3DModelHookReset
#define Hu3DModelHookReset fn_80027508
#endif
#ifndef Hu3DModelLightBitReset
#define Hu3DModelLightBitReset fn_80029E44
#endif
#ifndef Hu3DModelLightBitSet
#define Hu3DModelLightBitSet fn_80029E00
#endif
#ifndef Hu3DModelLightIdGet
#define Hu3DModelLightIdGet fn_80029D24
#endif
#ifndef Hu3DModelLightInfoSet
#define Hu3DModelLightInfoSet fn_80029850
#endif
#ifndef Hu3DModelLinkDieCreate
#define Hu3DModelLinkDieCreate fn_80036EBC
#endif
#ifndef Hu3DModelMatHookSet
#define Hu3DModelMatHookSet fn_80027884
#endif
#ifndef Hu3DModelMotionAttrGet
#define Hu3DModelMotionAttrGet fn_80026AB8
#endif
#ifndef Hu3DModelMtxGet
#define Hu3DModelMtxGet fn_800269A0
#endif
#ifndef Hu3DModelMtxSet
#define Hu3DModelMtxSet fn_80026958
#endif
#ifndef Hu3DModelObjDraw
#define Hu3DModelObjDraw fn_800247C4
#endif
#ifndef Hu3DModelObjDrawInit
#define Hu3DModelObjDrawInit fn_8002472C
#endif
#ifndef Hu3DModelObjMtxGet
#define Hu3DModelObjMtxGet fn_80023398
#endif
#ifndef Hu3DModelObjPtrDraw
#define Hu3DModelObjPtrDraw fn_80024850
#endif
#ifndef Hu3DModelProjectionReset
#define Hu3DModelProjectionReset fn_800276DC
#endif
#ifndef Hu3DModelProjectionSet
#define Hu3DModelProjectionSet fn_8002769C
#endif
#ifndef Hu3DModelReflectTypeSet
#define Hu3DModelReflectTypeSet fn_800277D0
#endif
#ifndef Hu3DModelRotSet
#define Hu3DModelRotSet fn_80026808
#endif
#ifndef Hu3DModelRotSetV
#define Hu3DModelRotSetV fn_80026838
#endif
#ifndef Hu3DModelScaleSetV
#define Hu3DModelScaleSetV fn_800268E0
#endif
#ifndef Hu3DModelShadowDispOff
#define Hu3DModelShadowDispOff fn_80026FCC
#endif
#ifndef Hu3DModelShadowDispOn
#define Hu3DModelShadowDispOn fn_80026F9C
#endif
#ifndef Hu3DModelShadowMapObjReset
#define Hu3DModelShadowMapObjReset fn_80027138
#endif
#ifndef Hu3DModelShadowMapObjTPLvlSet
#define Hu3DModelShadowMapObjTPLvlSet fn_80027290
#endif
#ifndef Hu3DModelShadowReset
#define Hu3DModelShadowReset fn_80026EF0
#endif
#ifndef Hu3DModelShadowSet
#define Hu3DModelShadowSet fn_80026E44
#endif
#ifndef Hu3DModelTPLvlSet
#define Hu3DModelTPLvlSet fn_80026CBC
#endif
#ifndef Hu3DMotionAllKill
#define Hu3DMotionAllKill fn_8002C7BC
#endif
#ifndef Hu3DMotionAttrReset
#define Hu3DMotionAttrReset fn_8002DCA8
#endif
#ifndef Hu3DMotionAttrSet
#define Hu3DMotionAttrSet fn_8002DC74
#endif
#ifndef Hu3DMotionClusterMaxTimeGet
#define Hu3DMotionClusterMaxTimeGet fn_8002D374
#endif
#ifndef Hu3DMotionClusterNoSet
#define Hu3DMotionClusterNoSet fn_8002D160
#endif
#ifndef Hu3DMotionClusterReset
#define Hu3DMotionClusterReset fn_8002D248
#endif
#ifndef Hu3DMotionClusterTimeSet
#define Hu3DMotionClusterTimeSet fn_8002D340
#endif
#ifndef Hu3DMotionEndCheck
#define Hu3DMotionEndCheck fn_8002D75C
#endif
#ifndef Hu3DMotionForceSet
#define Hu3DMotionForceSet fn_8002DA64
#endif
#ifndef Hu3DMotionInit
#define Hu3DMotionInit fn_8002C47C
#endif
#ifndef Hu3DMotionMaxTimeGet
#define Hu3DMotionMaxTimeGet fn_8002D530
#endif
#ifndef Hu3DMotionModelCreate
#define Hu3DMotionModelCreate fn_8002C564
#endif
#ifndef Hu3DMotionNoMotSet
#define Hu3DMotionNoMotSet fn_8002D8BC
#endif
#ifndef Hu3DMotionOverlayEndCheck
#define Hu3DMotionOverlayEndCheck fn_8002CBB0
#endif
#ifndef Hu3DMotionOverlayMaxTimeGet
#define Hu3DMotionOverlayMaxTimeGet fn_8002CB24
#endif
#ifndef Hu3DMotionOverlayReset
#define Hu3DMotionOverlayReset fn_8002CAF0
#endif
#ifndef Hu3DMotionOverlaySet
#define Hu3DMotionOverlaySet fn_8002CAA8
#endif
#ifndef Hu3DMotionOverlaySpeedSet
#define Hu3DMotionOverlaySpeedSet fn_8002CB98
#endif
#ifndef Hu3DMotionOverlayTimeGet
#define Hu3DMotionOverlayTimeGet fn_8002CB0C
#endif
#ifndef Hu3DMotionOverlayTimeSet
#define Hu3DMotionOverlayTimeSet fn_8002CB64
#endif
#ifndef Hu3DMotionSet
#define Hu3DMotionSet fn_8002C95C
#endif
#ifndef Hu3DMotionShapeIDGet
#define Hu3DMotionShapeIDGet fn_8002CF58
#endif
#ifndef Hu3DMotionShapeMaxTimeGet
#define Hu3DMotionShapeMaxTimeGet fn_8002CFE4
#endif
#ifndef Hu3DMotionShapeReset
#define Hu3DMotionShapeReset fn_8002D22C
#endif
#ifndef Hu3DMotionShapeSet
#define Hu3DMotionShapeSet fn_8002CEB0
#endif
#ifndef Hu3DMotionShapeSpeedSet
#define Hu3DMotionShapeSpeedSet fn_8002CF70
#endif
#ifndef Hu3DMotionShapeStartEndSet
#define Hu3DMotionShapeStartEndSet fn_8002D024
#endif
#ifndef Hu3DMotionShapeTimeGet
#define Hu3DMotionShapeTimeGet fn_8002CFCC
#endif
#ifndef Hu3DMotionShapeTimeSet
#define Hu3DMotionShapeTimeSet fn_8002CF98
#endif
#ifndef Hu3DMotionShiftIDGet
#define Hu3DMotionShiftIDGet fn_8002D3EC
#endif
#ifndef Hu3DMotionShiftSpeedSet
#define Hu3DMotionShiftSpeedSet fn_8002D894
#endif
#ifndef Hu3DMotionShiftStartEndSet
#define Hu3DMotionShiftStartEndSet fn_8002D678
#endif
#ifndef Hu3DMotionShiftTimeGet
#define Hu3DMotionShiftTimeGet fn_8002D508
#endif
#ifndef Hu3DMotionShiftTimeSet
#define Hu3DMotionShiftTimeSet fn_80030A88
#endif
#ifndef Hu3DMotionStartEndSet
#define Hu3DMotionStartEndSet fn_8002D730
#endif
#ifndef Hu3DMotionTimeGet
#define Hu3DMotionTimeGet fn_8002D4E0
#endif
#ifndef Hu3DMotionTimeSet
#define Hu3DMotionTimeSet fn_8002D414
#endif
#ifndef Hu3DMotionTimingHookSet
#define Hu3DMotionTimingHookSet fn_8002DB98
#endif
#ifndef Hu3DObjHookSet
#define Hu3DObjHookSet fn_800248C4
#endif
#ifndef Hu3DParManAllKill
#define Hu3DParManAllKill fn_800339C8
#endif
#ifndef Hu3DParManCreate
#define Hu3DParManCreate fn_800334F4
#endif
#ifndef Hu3DParManKill
#define Hu3DParManKill fn_8003383C
#endif
#ifndef Hu3DParManLayerSet
#define Hu3DParManLayerSet fn_80033E64
#endif
#ifndef Hu3DParticleAnimModeSet
#define Hu3DParticleAnimModeSet fn_800327B8
#endif
#ifndef Hu3DParticleAttrReset
#define Hu3DParticleAttrReset fn_80032740
#endif
#ifndef Hu3DParticleAttrSet
#define Hu3DParticleAttrSet fn_80032704
#endif
#ifndef Hu3DParticleBlendModeSet
#define Hu3DParticleBlendModeSet fn_8003269C
#endif
#ifndef Hu3DParticleCntSet
#define Hu3DParticleCntSet fn_80032780
#endif
#ifndef Hu3DParticleColSet
#define Hu3DParticleColSet fn_800325B0
#endif
#ifndef Hu3DParticleHookSet
#define Hu3DParticleHookSet fn_800326D0
#endif
#ifndef Hu3DParticleScaleSet
#define Hu3DParticleScaleSet fn_800324E0
#endif
#ifndef Hu3DParticleTPLvlSet
#define Hu3DParticleTPLvlSet fn_80032620
#endif
#ifndef Hu3DParticleZRotSet
#define Hu3DParticleZRotSet fn_80032548
#endif
#ifndef Hu3DPauseF
#define Hu3DPauseF lbl_802C019E
#endif
#ifndef Hu3DPreProc
#define Hu3DPreProc fn_80024CAC
#endif
#ifndef Hu3DProjectionNum
#define Hu3DProjectionNum lbl_802C01A8
#endif
#ifndef Hu3DReflectModelAnim
#define Hu3DReflectModelAnim lbl_802C0194
#endif
#ifndef Hu3DReflectModelId
#define Hu3DReflectModelId lbl_802C0198
#endif
#ifndef Hu3DReflectModelSet
#define Hu3DReflectModelSet fn_800277FC
#endif
#ifndef Hu3DReflectNoSet
#define Hu3DReflectNoSet fn_8002A2A4
#endif
#ifndef Hu3DShadowColSet
#define Hu3DShadowColSet fn_8002AAB4
#endif
#ifndef Hu3DShadowMultiColSet
#define Hu3DShadowMultiColSet fn_8002AA3C
#endif
#ifndef Hu3DShadowMultiPosSet
#define Hu3DShadowMultiPosSet fn_8002A674
#endif
#ifndef Hu3DShadowMultiTPLvlSet
#define Hu3DShadowMultiTPLvlSet fn_8002A7D8
#endif
#ifndef Hu3DShineF
#define Hu3DShineF lbl_802C0184
#endif
#ifndef Hu3DShineSet
#define Hu3DShineSet fn_8002A390
#endif
#ifndef Hu3DSubMotionExec
#define Hu3DSubMotionExec fn_8002ECDC
#endif
#ifndef Hu3DSubMotionReset
#define Hu3DSubMotionReset fn_800309F4
#endif
#ifndef Hu3DSubMotionSet
#define Hu3DSubMotionSet fn_800308F0
#endif
#ifndef Hu3DSubMotionTimeSet
#define Hu3DSubMotionTimeSet fn_80030A4C
#endif
#ifndef Hu3DTexLoad
#define Hu3DTexLoad fn_800360D8
#endif
#ifndef Hu3DTexScrollAllKill
#define Hu3DTexScrollAllKill fn_80031E90
#endif
#ifndef Hu3DTexScrollCreate
#define Hu3DTexScrollCreate fn_80031C10
#endif
#ifndef Hu3DTexScrollKill
#define Hu3DTexScrollKill fn_80031DB4
#endif
#ifndef Hu3DWaterCameraSet
#define Hu3DWaterCameraSet fn_8003546C
#endif
#ifndef Hu3DWaterCreate
#define Hu3DWaterCreate fn_80034F8C
#endif
#ifndef Hu3DWaterData
#define Hu3DWaterData lbl_80264C78
#endif
#ifndef Hu3DWaterGlowSet
#define Hu3DWaterGlowSet fn_8003532C
#endif
#ifndef Hu3DWaterHiliteSet
#define Hu3DWaterHiliteSet fn_800353FC
#endif
#ifndef Hu3DWaterHiliteTPLvlSet
#define Hu3DWaterHiliteTPLvlSet fn_80035438
#endif
#ifndef Hu3DWaterIndTexMtxSet
#define Hu3DWaterIndTexMtxSet fn_8003536C
#endif
#ifndef Hu3DWaterPadYSet
#define Hu3DWaterPadYSet fn_8003530C
#endif
#ifndef Hu3DWaterTexPosSet
#define Hu3DWaterTexPosSet fn_800352BC
#endif
#ifndef Hu3DWaterTexScaleSet
#define Hu3DWaterTexScaleSet fn_800352E4
#endif
#ifndef Hu3DWaterWaveCreate
#define Hu3DWaterWaveCreate fn_8003548C
#endif
#ifndef Hu3DZClearLayerSet
#define Hu3DZClearLayerSet fn_8002C2AC
#endif
#ifndef HuARDMACheck
#define HuARDMACheck fn_80055FB4
#endif
#ifndef HuDataClose
#define HuDataClose fn_80009740
#endif
#ifndef HuDataDirRead
#define HuDataDirRead fn_800078C8
#endif
#ifndef HuDataDirReadNumAsync
#define HuDataDirReadNumAsync fn_800080C8
#endif
#ifndef HuDataGetSize
#define HuDataGetSize fn_8000963C
#endif
#ifndef HuDataGetStatus
#define HuDataGetStatus fn_800077AC
#endif
#ifndef HuDataRead
#define HuDataRead fn_800082D0
#endif
#ifndef HuDataReadChk
#define HuDataReadChk fn_80007738
#endif
#ifndef HuDataReadNum
#define HuDataReadNum fn_80008634
#endif
#ifndef HuDataReadNumHeapShortForce
#define HuDataReadNumHeapShortForce fn_80009B04
#endif
#ifndef HuDataSelHeapRead
#define HuDataSelHeapRead fn_800089EC
#endif
#ifndef HuPadBtn
#define HuPadBtn lbl_802C0010
#endif
#ifndef HuPadBtnRep
#define HuPadBtnRep lbl_802C0000
#endif
#ifndef HuPadDStk
#define HuPadDStk lbl_802BFFE4
#endif
#ifndef HuPadDStkDown
#define HuPadDStkDown lbl_802BFFDC
#endif
#ifndef HuPadRumbleAllStop
#define HuPadRumbleAllStop fn_80006F3C
#endif
#ifndef HuPadRumbleGet
#define HuPadRumbleGet fn_80006FC0
#endif
#ifndef HuPadRumbleSet
#define HuPadRumbleSet fn_80006E70
#endif
#ifndef HuPadRumbleStop
#define HuPadRumbleStop fn_80006ECC
#endif
#ifndef HuPadStkDirGet
#define HuPadStkDirGet fn_80006B90
#endif
#ifndef HuPadStkX
#define HuPadStkX lbl_802BFFFC
#endif
#ifndef HuPadStkXf
#define HuPadStkXf lbl_8024C7D8
#endif
#ifndef HuPadStkY
#define HuPadStkY lbl_802BFFF8
#endif
#ifndef HuPadStkYf
#define HuPadStkYf lbl_8024C7E8
#endif
#ifndef HuPadSubStkDirGet
#define HuPadSubStkDirGet fn_80006D00
#endif
#ifndef HuPadSubStkX
#define HuPadSubStkX lbl_802BFFF4
#endif
#ifndef HuPadSubStkXf
#define HuPadSubStkXf lbl_8024C7F8
#endif
#ifndef HuPadSubStkY
#define HuPadSubStkY lbl_802BFFF0
#endif
#ifndef HuPadSubStkYf
#define HuPadSubStkYf lbl_8024C808
#endif
#ifndef HuPadTrigL
#define HuPadTrigL lbl_802BFFEC
#endif
#ifndef HuPadTrigLf
#define HuPadTrigLf lbl_8024C818
#endif
#ifndef HuPadTrigR
#define HuPadTrigR lbl_802BFFE8
#endif
#ifndef HuPadTrigRf
#define HuPadTrigRf lbl_8024C828
#endif
#ifndef MgActorColAttrParamGet
#define MgActorColAttrParamGet fn_800870D4
#endif
#ifndef MgActorColAttrParamSet
#define MgActorColAttrParamSet fn_800870A4
#endif
#ifndef MgActorColAttrReset
#define MgActorColAttrReset fn_8008062C
#endif
#ifndef MgActorColAttrSet
#define MgActorColAttrSet fn_800805CC
#endif
#ifndef MgActorColCodeGet
#define MgActorColCodeGet fn_80086DD0
#endif
#ifndef MgActorColMapInit
#define MgActorColMapInit fn_800804E8
#endif
#ifndef MgActorColMapMaskSet
#define MgActorColMapMaskSet fn_80080D7C
#endif
#ifndef MgActorColMapPolyGet
#define MgActorColMapPolyGet fn_80086910
#endif
#ifndef MgActorColMaskSet
#define MgActorColMaskSet fn_80080DD4
#endif
#ifndef MgActorColMeshGet
#define MgActorColMeshGet fn_80086CE8
#endif
#ifndef MgActorColNormalGet
#define MgActorColNormalGet fn_80086D54
#endif
#ifndef MgActorCreate
#define MgActorCreate fn_80080B04
#endif
#ifndef MgActorExec
#define MgActorExec fn_800856A8
#endif
#ifndef MgActorGravitySet
#define MgActorGravitySet fn_80086CBC
#endif
#ifndef MgActorObjectSetup
#define MgActorObjectSetup fn_80080418
#endif
#ifndef MgActorPosGet
#define MgActorPosGet fn_80086BC8
#endif
#ifndef MgActorPosSet
#define MgActorPosSet fn_80086AA8
#endif
#ifndef MgActorPosSetRaw
#define MgActorPosSetRaw fn_80086B04
#endif
#ifndef MgActorRotYGet
#define MgActorRotYGet fn_80086CB0
#endif
#ifndef MgActorRotYSet
#define MgActorRotYSet fn_80086CA8
#endif
#ifndef MgActorVecChase
#define MgActorVecChase fn_8007EB24
#endif
#ifndef MgActorVelSet
#define MgActorVelSet fn_80086CCC
#endif
#ifndef MgActorVelYSet
#define MgActorVelYSet fn_80086CC4
#endif
#ifndef MgPlayerAttrCheck
#define MgPlayerAttrCheck fn_8008717C
#endif
#ifndef MgPlayerAttrReset
#define MgPlayerAttrReset fn_80087168
#endif
#ifndef MgPlayerAttrSet
#define MgPlayerAttrSet fn_80087158
#endif
#ifndef MgPlayerColDisable
#define MgPlayerColDisable fn_80086F44
#endif
#ifndef MgPlayerColEnable
#define MgPlayerColEnable fn_80086FA0
#endif
#ifndef MgPlayerComStkOff
#define MgPlayerComStkOff fn_8007E888
#endif
#ifndef MgPlayerComStkOn
#define MgPlayerComStkOn fn_8007E818
#endif
#ifndef MgPlayerDespawn
#define MgPlayerDespawn fn_80086E3C
#endif
#ifndef MgPlayerModeAttrCheck
#define MgPlayerModeAttrCheck fn_80087148
#endif
#ifndef MgPlayerModeAttrSet
#define MgPlayerModeAttrSet fn_80087124
#endif
#ifndef MgPlayerModeFuncSet
#define MgPlayerModeFuncSet fn_800806DC
#endif
#ifndef MgPlayerModeSet
#define MgPlayerModeSet fn_8007EEBC
#endif
#ifndef MgPlayerPadSet
#define MgPlayerPadSet fn_80080520
#endif
#ifndef MgPlayerSpawn
#define MgPlayerSpawn fn_80086F00
#endif
#ifndef MgPlayerStunSet
#define MgPlayerStunSet fn_8008718C
#endif
#ifndef MgPlayerVibrateCreate
#define MgPlayerVibrateCreate fn_8007ED60
#endif
#ifndef MgPlayerVibrateKill
#define MgPlayerVibrateKill fn_8007EDBC
#endif
#ifndef MgSeqCreate
#define MgSeqCreate fn_80070788
#endif
#ifndef MgSeqDrawSet
#define MgSeqDrawSet fn_80071C70
#endif
#ifndef MgSeqFrameNoGet
#define MgSeqFrameNoGet fn_80071DE4
#endif
#ifndef MgSeqFrameNoSet
#define MgSeqFrameNoSet fn_80071DEC
#endif
#ifndef MgSeqGameMesIdGet
#define MgSeqGameMesIdGet fn_80071DF4
#endif
#ifndef MgSeqModeChangeOff
#define MgSeqModeChangeOff fn_80071B08
#endif
#ifndef MgSeqModeChangeOn
#define MgSeqModeChangeOn fn_80071B30
#endif
#ifndef MgSeqModeGet
#define MgSeqModeGet fn_80071A8C
#endif
#ifndef MgSeqModeHookAdd
#define MgSeqModeHookAdd fn_80071D20
#endif
#ifndef MgSeqModeNext
#define MgSeqModeNext fn_80071A9C
#endif
#ifndef MgSeqModeSet
#define MgSeqModeSet fn_80071AC4
#endif
#ifndef MgSeqRecordSet
#define MgSeqRecordSet fn_80071BAC
#endif
#ifndef MgSeqTimerValueGet
#define MgSeqTimerValueGet fn_80071B58
#endif
#ifndef MgSeqWinnerSet
#define MgSeqWinnerSet fn_80071C18
#endif
#ifndef ObjConstantMake
#define ObjConstantMake fn_800215B4
#endif
#ifndef PGMaxPos
#define PGMaxPos lbl_8025FDF8
#endif
#ifndef PGMinPos
#define PGMinPos lbl_8025FE04
#endif
#ifndef SetObjCameraMotion
#define SetObjCameraMotion fn_8002F780
#endif
#ifndef SetObjLightMotion
#define SetObjLightMotion fn_8002FD84
#endif
#ifndef SetObjMatMotion
#define SetObjMatMotion fn_8002F334
#endif
#ifndef _CharFXPlay
#define _CharFXPlay fn_800591C8
#endif
#ifndef _CheckFlag
#define _CheckFlag fn_8006A124
#endif
#ifndef hiliteAnim
#define hiliteAnim lbl_802607B4
#endif
#ifndef mbMalloc
#define mbMalloc fn_802137C0
#endif
#ifndef omCameraViewCheck
#define omCameraViewCheck fn_8003EB94
#endif
#ifndef omCameraViewInit
#define omCameraViewInit fn_8003E440
#endif
#ifndef omCameraViewMove
#define omCameraViewMove fn_8003E7A0
#endif
#ifndef omCameraViewMoveMulti
#define omCameraViewMoveMulti fn_8003E62C
#endif
#ifndef omCameraViewMoveSimple
#define omCameraViewMoveSimple fn_8003EA54
#endif
#ifndef omCameraViewMoveSimpleMulti
#define omCameraViewMoveSimpleMulti fn_8003E8E4
#endif
#ifndef omCameraViewSet
#define omCameraViewSet fn_8003E5A4
#endif
#ifndef omCameraViewSetMulti
#define omCameraViewSetMulti fn_8003E488
#endif
#ifndef omCurrentOvlGet
#define omCurrentOvlGet fn_8003B774
#endif
#ifndef omDBGSysKeyObj
#define omDBGSysKeyObj lbl_802C0260
#endif
#ifndef omDBGSystemKeyCheckSetup
#define omDBGSystemKeyCheckSetup fn_8003E12C
#endif
#ifndef omMasterInit
#define omMasterInit fn_8003A2A4
#endif
#ifndef omObjManPause
#define omObjManPause fn_8003B674
#endif
#ifndef omPauseChk
#define omPauseChk fn_8003B748
#endif
#ifndef omSysPauseCtrl
#define omSysPauseCtrl fn_8003E3F0
#endif
#ifndef omSystemKeyCheck
#define omSystemKeyCheck fn_8003E1A4
#endif
#ifndef omUPauseFlag
#define omUPauseFlag lbl_802C0234
#endif
#ifndef omVibrate
#define omVibrate fn_8006A030
#endif
#ifndef omdispinfo
#define omdispinfo lbl_802C0230
#endif
#ifndef omovlevtno
#define omovlevtno lbl_802C0248
#endif
#ifndef omovlstat
#define omovlstat lbl_802C0240
#endif
#ifndef reflectMapNo
#define reflectMapNo lbl_802C01C0
#endif
#ifndef toonAnim
#define toonAnim lbl_802C01BC
#endif
#ifndef totalMatCnted
#define totalMatCnted lbl_802C011C
#endif
#ifndef totalPolyCnted
#define totalPolyCnted lbl_802C0124
#endif
#ifndef totalTexCacheCnted
#define totalTexCacheCnted lbl_802C010C
#endif
#ifndef totalTexCnted
#define totalTexCnted lbl_802C0114
#endif

/* constants and macros the decomp removed */
#ifndef ANIM_BMP_A8
#define ANIM_BMP_A8 9
#endif
#ifndef ANIM_BMP_CMPR
#define ANIM_BMP_CMPR 10
#endif
#ifndef ANIM_BMP_I8
#define ANIM_BMP_I8 7
#endif
#ifndef ANIM_BMP_IA4
#define ANIM_BMP_IA4 6
#endif
#ifndef ANIM_BMP_IA8
#define ANIM_BMP_IA8 5
#endif
#ifndef ANIM_BMP_RGB565
#define ANIM_BMP_RGB565 1
#endif
#ifndef ANIM_BMP_RGB5A3
#define ANIM_BMP_RGB5A3 2
#endif
#ifndef ANIM_BMP_RGBA8
#define ANIM_BMP_RGBA8 0
#endif
#ifndef CHARVOICEID
#define CHARVOICEID(no) (MSM_SE_CHARVOICE_MARIO+(no))
#endif
#ifndef CHAR_MODEL0
#define CHAR_MODEL0 (1 << 0)
#endif
#ifndef CHAR_MODEL1
#define CHAR_MODEL1 (1 << 1)
#endif
#ifndef CHAR_MODEL2
#define CHAR_MODEL2 (1 << 2)
#endif
#ifndef CHAR_MODEL3
#define CHAR_MODEL3 (1 << 3)
#endif
#ifndef CHAR_MODEL_MAX
#define CHAR_MODEL_MAX 4
#endif
#ifndef CHAR_NPC_NONE
#define CHAR_NPC_NONE -1
#endif
#ifndef FLAG_BOARD_OPENING
#define FLAG_BOARD_OPENING 65537
#endif
#ifndef FLAG_BOARD_TUTORIAL
#define FLAG_BOARD_TUTORIAL 65550
#endif
#ifndef FLAG_GROUP_COMMON
#define FLAG_GROUP_COMMON 65536
#endif
#ifndef FLAG_MG_PRACTICE
#define FLAG_MG_PRACTICE 65551
#endif
#ifndef GW_MESS_SPEED_FAST
#define GW_MESS_SPEED_FAST 0
#endif
#ifndef GW_MESS_SPEED_MAX
#define GW_MESS_SPEED_MAX 3
#endif
#ifndef GW_MESS_SPEED_NORMAL
#define GW_MESS_SPEED_NORMAL 1
#endif
#ifndef GW_MESS_SPEED_SLOW
#define GW_MESS_SPEED_SLOW 2
#endif
#ifndef GW_MGNO_BASE
#define GW_MGNO_BASE 601
#endif
#ifndef GW_PLAYER_COM_DIF_EASY
#define GW_PLAYER_COM_DIF_EASY 0
#endif
#ifndef GW_PLAYER_COM_DIF_MAX
#define GW_PLAYER_COM_DIF_MAX 4
#endif
#ifndef GW_PLAYER_COM_DIF_VERYHARD
#define GW_PLAYER_COM_DIF_VERYHARD 3
#endif
#ifndef GW_SAVE_MODE_MAX
#define GW_SAVE_MODE_MAX 3
#endif
#ifndef GW_SAVE_MODE_NEVER
#define GW_SAVE_MODE_NEVER 1
#endif
#ifndef GW_SINGLE_MGWIN_MAX
#define GW_SINGLE_MGWIN_MAX 99
#endif
#ifndef HSF_BMPFMT_CI_RGB565
#define HSF_BMPFMT_CI_RGB565 9
#endif
#ifndef HSF_BMPFMT_CI_RGB5A3
#define HSF_BMPFMT_CI_RGB5A3 10
#endif
#ifndef HSF_BMPFMT_CMPR
#define HSF_BMPFMT_CMPR 7
#endif
#ifndef HSF_BMPFMT_I4
#define HSF_BMPFMT_I4 0
#endif
#ifndef HSF_BMPFMT_I8
#define HSF_BMPFMT_I8 1
#endif
#ifndef HSF_BMPFMT_IA4
#define HSF_BMPFMT_IA4 2
#endif
#ifndef HSF_BMPFMT_IA8
#define HSF_BMPFMT_IA8 3
#endif
#ifndef HSF_BMPFMT_RGB565
#define HSF_BMPFMT_RGB565 4
#endif
#ifndef HSF_BMPFMT_RGBA8
#define HSF_BMPFMT_RGBA8 6
#endif
#ifndef HSF_CHANNEL_64
#define HSF_CHANNEL_64 64
#endif
#ifndef HSF_CHANNEL_BITMAP
#define HSF_CHANNEL_BITMAP 67
#endif
#ifndef HSF_CHANNEL_COLOR_B
#define HSF_CHANNEL_COLOR_B 51
#endif
#ifndef HSF_CHANNEL_COLOR_G
#define HSF_CHANNEL_COLOR_G 50
#endif
#ifndef HSF_CHANNEL_COLOR_R
#define HSF_CHANNEL_COLOR_R 49
#endif
#ifndef HSF_CHANNEL_DISPOFF
#define HSF_CHANNEL_DISPOFF 26
#endif
#ifndef HSF_CHANNEL_FAR
#define HSF_CHANNEL_FAR 18
#endif
#ifndef HSF_CHANNEL_FOV
#define HSF_CHANNEL_FOV 15
#endif
#ifndef HSF_CHANNEL_INVALPHA
#define HSF_CHANNEL_INVALPHA 57
#endif
#ifndef HSF_CHANNEL_KCOLOR
#define HSF_CHANNEL_KCOLOR 62
#endif
#ifndef HSF_CHANNEL_LIGHTCOLOR_B
#define HSF_CHANNEL_LIGHTCOLOR_B 45
#endif
#ifndef HSF_CHANNEL_LIGHTCOLOR_G
#define HSF_CHANNEL_LIGHTCOLOR_G 44
#endif
#ifndef HSF_CHANNEL_LIGHTCOLOR_R
#define HSF_CHANNEL_LIGHTCOLOR_R 43
#endif
#ifndef HSF_CHANNEL_LITCOLOR_B
#define HSF_CHANNEL_LITCOLOR_B 2
#endif
#ifndef HSF_CHANNEL_LITCOLOR_G
#define HSF_CHANNEL_LITCOLOR_G 1
#endif
#ifndef HSF_CHANNEL_LITCOLOR_R
#define HSF_CHANNEL_LITCOLOR_R 0
#endif
#ifndef HSF_CHANNEL_LOCK
#define HSF_CHANNEL_LOCK 24
#endif
#ifndef HSF_CHANNEL_NBT_TPLVL
#define HSF_CHANNEL_NBT_TPLVL 63
#endif
#ifndef HSF_CHANNEL_NEAR
#define HSF_CHANNEL_NEAR 17
#endif
#ifndef HSF_CHANNEL_POSY
#define HSF_CHANNEL_POSY 9
#endif
#ifndef HSF_CHANNEL_POSZ
#define HSF_CHANNEL_POSZ 10
#endif
#ifndef HSF_CHANNEL_REFALPHA
#define HSF_CHANNEL_REFALPHA 60
#endif
#ifndef HSF_CHANNEL_ROTX
#define HSF_CHANNEL_ROTX 28
#endif
#ifndef HSF_CHANNEL_ROTY
#define HSF_CHANNEL_ROTY 29
#endif
#ifndef HSF_CHANNEL_ROTZ
#define HSF_CHANNEL_ROTZ 30
#endif
#ifndef HSF_CHANNEL_SCALEX
#define HSF_CHANNEL_SCALEX 31
#endif
#ifndef HSF_CHANNEL_SCALEY
#define HSF_CHANNEL_SCALEY 32
#endif
#ifndef HSF_CHANNEL_SCALEZ
#define HSF_CHANNEL_SCALEZ 33
#endif
#ifndef HSF_CHANNEL_SHADOWCOLOR_B
#define HSF_CHANNEL_SHADOWCOLOR_B 54
#endif
#ifndef HSF_CHANNEL_SHADOWCOLOR_G
#define HSF_CHANNEL_SHADOWCOLOR_G 53
#endif
#ifndef HSF_CHANNEL_SHADOWCOLOR_R
#define HSF_CHANNEL_SHADOWCOLOR_R 52
#endif
#ifndef HSF_CHANNEL_TARGETX
#define HSF_CHANNEL_TARGETX 11
#endif
#ifndef HSF_CHANNEL_TARGETY
#define HSF_CHANNEL_TARGETY 12
#endif
#ifndef HSF_CHANNEL_TARGETZ
#define HSF_CHANNEL_TARGETZ 13
#endif
#ifndef HSF_CHANNEL_UPROT
#define HSF_CHANNEL_UPROT 14
#endif
#ifndef HSF_FLAG_NEAR
#define HSF_FLAG_NEAR 0x40
#endif
#ifndef HSF_MATERIAL_BBOARD
#define HSF_MATERIAL_BBOARD (1 << 0)
#endif
#ifndef HSF_MATERIAL_GETPASS
#define HSF_MATERIAL_GETPASS(matPtr, passNo) ((matPtr)->pass & 0xF0)
#endif
#ifndef HSF_MATERIAL_NOCULL
#define HSF_MATERIAL_NOCULL (1 << 1)
#endif
#ifndef HSF_MATERIAL_SETHILITETYPE
#define HSF_MATERIAL_SETHILITETYPE(matPtr, hiliteType) ((matPtr)->pass = (((matPtr)->pass & 0xF)|(hiliteType)))
#endif
#ifndef HSF_MATERIAL_SETPASS
#define HSF_MATERIAL_SETPASS(matPtr, passNo) ((matPtr)->pass = (((matPtr)->pass & 0xF0)|(passNo)))
#endif
#ifndef HSF_MATERIAL_SHADOW
#define HSF_MATERIAL_SHADOW (1 << 2)
#endif
#ifndef HSF_MATERIAL_SHADOWMAP
#define HSF_MATERIAL_SHADOWMAP (1 << 3)
#endif
#ifndef HSF_OBJ_JOINT
#define HSF_OBJ_JOINT 4
#endif
#ifndef HSF_OBJ_MAP
#define HSF_OBJ_MAP 9
#endif
#ifndef HSF_OBJ_NULL1
#define HSF_OBJ_NULL1 0
#endif
#ifndef HSF_OBJ_NULL2
#define HSF_OBJ_NULL2 5
#endif
#ifndef HSF_OBJ_NULL3
#define HSF_OBJ_NULL3 6
#endif
#ifndef HU3D_ANIM_ATTR_ANIMON
#define HU3D_ANIM_ATTR_ANIMON (1 << 0)
#endif
#ifndef HU3D_ANIM_ATTR_LOOP
#define HU3D_ANIM_ATTR_LOOP (1 << 1)
#endif
#ifndef HU3D_ANIM_ATTR_NONE
#define HU3D_ANIM_ATTR_NONE 0
#endif
#ifndef HU3D_ANIM_ATTR_NOUSE
#define HU3D_ANIM_ATTR_NOUSE (1 << 2)
#endif
#ifndef HU3D_ANIM_ATTR_PAUSE
#define HU3D_ANIM_ATTR_PAUSE (1 << 5)
#endif
#ifndef HU3D_ATTRANIM_ATTR_ANIM2D
#define HU3D_ATTRANIM_ATTR_ANIM2D (1 << 0)
#endif
#ifndef HU3D_ATTRANIM_ATTR_ANIM3D
#define HU3D_ATTRANIM_ATTR_ANIM3D (1 << 2)
#endif
#ifndef HU3D_ATTRANIM_ATTR_BMPANIM
#define HU3D_ATTRANIM_ATTR_BMPANIM (1 << 3)
#endif
#ifndef HU3D_ATTRANIM_ATTR_NONE
#define HU3D_ATTRANIM_ATTR_NONE 0
#endif
#ifndef HU3D_ATTRANIM_ATTR_TEXMTX
#define HU3D_ATTRANIM_ATTR_TEXMTX (1 << 1)
#endif
#ifndef HU3D_ATTR_CAMERA_MOTON
#define HU3D_ATTR_CAMERA_MOTON (1 << 13)
#endif
#ifndef HU3D_ATTR_CURVE_MOTOFF
#define HU3D_ATTR_CURVE_MOTOFF (1 << 19)
#endif
#ifndef HU3D_ATTR_DIE
#define HU3D_ATTR_DIE (1 << 27)
#endif
#ifndef HU3D_ATTR_LINK
#define HU3D_ATTR_LINK (1 << 20)
#endif
#ifndef HU3D_ATTR_LLIGHT
#define HU3D_ATTR_LLIGHT (1 << 12)
#endif
#ifndef HU3D_ATTR_MOT_EXEC
#define HU3D_ATTR_MOT_EXEC (1 << 11)
#endif
#ifndef HU3D_ATTR_MOT_RESET_LOCK
#define HU3D_ATTR_MOT_RESET_LOCK (1 << 0)
#endif
#ifndef HU3D_ATTR_MOT_SLOW
#define HU3D_ATTR_MOT_SLOW (1 << 8)
#endif
#ifndef HU3D_ATTR_NOCULL
#define HU3D_ATTR_NOCULL (1 << 14)
#endif
#ifndef HU3D_ATTR_NONE
#define HU3D_ATTR_NONE 0
#endif
#ifndef HU3D_ATTR_NOPAUSE
#define HU3D_ATTR_NOPAUSE (1 << 21)
#endif
#ifndef HU3D_ATTR_SHINE
#define HU3D_ATTR_SHINE (1 << 28)
#endif
#ifndef HU3D_ATTR_TEX_NEAR
#define HU3D_ATTR_TEX_NEAR (1 << 6)
#endif
#ifndef HU3D_ATTR_TPLVL_SET
#define HU3D_ATTR_TPLVL_SET (1 << 18)
#endif
#ifndef HU3D_CAM10
#define HU3D_CAM10 (1 << 10)
#endif
#ifndef HU3D_CAM11
#define HU3D_CAM11 (1 << 11)
#endif
#ifndef HU3D_CAM12
#define HU3D_CAM12 (1 << 12)
#endif
#ifndef HU3D_CAM13
#define HU3D_CAM13 (1 << 13)
#endif
#ifndef HU3D_CAM14
#define HU3D_CAM14 (1 << 14)
#endif
#ifndef HU3D_CAM15
#define HU3D_CAM15 (1 << 15)
#endif
#ifndef HU3D_CAM6
#define HU3D_CAM6 (1 << 6)
#endif
#ifndef HU3D_CAM7
#define HU3D_CAM7 (1 << 7)
#endif
#ifndef HU3D_CAM8
#define HU3D_CAM8 (1 << 8)
#endif
#ifndef HU3D_CAM9
#define HU3D_CAM9 (1 << 9)
#endif
#ifndef HU3D_CAM_ALL
#define HU3D_CAM_ALL ((1 << 16) - 1)
#endif
#ifndef HU3D_CAM_NONE
#define HU3D_CAM_NONE 0
#endif
#ifndef HU3D_CLUSTER_ATTR
#define HU3D_CLUSTER_ATTR ((s32)(3U << 30))
#endif
#ifndef HU3D_CLUSTER_ATTR_LOOP
#define HU3D_CLUSTER_ATTR_LOOP ((s32)((3U << 30) | (1U << 0)))
#endif
#ifndef HU3D_CLUSTER_ATTR_PAUSE
#define HU3D_CLUSTER_ATTR_PAUSE ((s32)((3U << 30) | (1U << 1)))
#endif
#ifndef HU3D_CLUSTER_ATTR_REV
#define HU3D_CLUSTER_ATTR_REV ((s32)((3U << 30) | (1U << 2)))
#endif
#ifndef HU3D_CLUSTER_MAX
#define HU3D_CLUSTER_MAX 4
#endif
#ifndef HU3D_CLUSTER_NONE
#define HU3D_CLUSTER_NONE -1
#endif
#ifndef HU3D_CONST_DISPOFF
#define HU3D_CONST_DISPOFF (1 << 13)
#endif
#ifndef HU3D_CONST_FORCE_POSX
#define HU3D_CONST_FORCE_POSX (1 << 4)
#endif
#ifndef HU3D_CONST_FORCE_POSY
#define HU3D_CONST_FORCE_POSY (1 << 5)
#endif
#ifndef HU3D_CONST_FORCE_POSZ
#define HU3D_CONST_FORCE_POSZ (1 << 6)
#endif
#ifndef HU3D_CONST_FORCE_ROTX
#define HU3D_CONST_FORCE_ROTX (1 << 7)
#endif
#ifndef HU3D_CONST_FORCE_ROTY
#define HU3D_CONST_FORCE_ROTY (1 << 8)
#endif
#ifndef HU3D_CONST_FORCE_ROTZ
#define HU3D_CONST_FORCE_ROTZ (1 << 9)
#endif
#ifndef HU3D_CONST_FORCE_SCALEX
#define HU3D_CONST_FORCE_SCALEX (1 << 20)
#endif
#ifndef HU3D_CONST_FORCE_SCALEY
#define HU3D_CONST_FORCE_SCALEY (1 << 21)
#endif
#ifndef HU3D_CONST_FORCE_SCALEZ
#define HU3D_CONST_FORCE_SCALEZ (1 << 22)
#endif
#ifndef HU3D_CONST_KCOLOR_XLU
#define HU3D_CONST_KCOLOR_XLU (1 << 1)
#endif
#ifndef HU3D_CONST_MATHOOK
#define HU3D_CONST_MATHOOK (1 << 17)
#endif
#ifndef HU3D_CONST_NONE
#define HU3D_CONST_NONE 0
#endif
#ifndef HU3D_CONST_REFLECT
#define HU3D_CONST_REFLECT (1 << 2)
#endif
#ifndef HU3D_CONST_SHADOW
#define HU3D_CONST_SHADOW (1 << 10)
#endif
#ifndef HU3D_CONST_XLUVERTEX
#define HU3D_CONST_XLUVERTEX (1 << 14)
#endif
#ifndef HU3D_GLIGHT_MAX
#define HU3D_GLIGHT_MAX 8
#endif
#ifndef HU3D_LAYER_HOOK_POST
#define HU3D_LAYER_HOOK_POST 8
#endif
#ifndef HU3D_LIGHTID_NONE
#define HU3D_LIGHTID_NONE -1
#endif
#ifndef HU3D_LIGHT_TYPE_INFINITYT
#define HU3D_LIGHT_TYPE_INFINITYT 1
#endif
#ifndef HU3D_LIGHT_TYPE_NONE
#define HU3D_LIGHT_TYPE_NONE -1
#endif
#ifndef HU3D_LIGHT_TYPE_POINT
#define HU3D_LIGHT_TYPE_POINT 2
#endif
#ifndef HU3D_LIGHT_TYPE_SPOT
#define HU3D_LIGHT_TYPE_SPOT 0
#endif
#ifndef HU3D_LIGHT_TYPE_STATIC
#define HU3D_LIGHT_TYPE_STATIC (1 << 15)
#endif
#ifndef HU3D_LLIGHT_MAX
#define HU3D_LLIGHT_MAX 48
#endif
#ifndef HU3D_MODEL_LLIGHT_MAX
#define HU3D_MODEL_LLIGHT_MAX 8
#endif
#ifndef HU3D_MOTATTR_EXECSHIFT
#define HU3D_MOTATTR_EXECSHIFT (HU3D_MOTATTR | (1 << 12))
#endif
#ifndef HU3D_MOTATTR_NONE
#define HU3D_MOTATTR_NONE 0
#endif
#ifndef HU3D_MOTATTR_OVL_LOOP
#define HU3D_MOTATTR_OVL_LOOP (HU3D_MOTATTR | (1 << 9))
#endif
#ifndef HU3D_MOTATTR_OVL_PAUSE
#define HU3D_MOTATTR_OVL_PAUSE (HU3D_MOTATTR | (1 << 10))
#endif
#ifndef HU3D_MOTATTR_OVL_REV
#define HU3D_MOTATTR_OVL_REV (HU3D_MOTATTR | (1 << 11))
#endif
#ifndef HU3D_MOTATTR_PAUSE
#define HU3D_MOTATTR_PAUSE (HU3D_MOTATTR | (1 << 1))
#endif
#ifndef HU3D_MOTATTR_REV
#define HU3D_MOTATTR_REV (HU3D_MOTATTR | (1 << 2))
#endif
#ifndef HU3D_MOTATTR_SHAPE_LOOP
#define HU3D_MOTATTR_SHAPE_LOOP (HU3D_MOTATTR | (1 << 6))
#endif
#ifndef HU3D_MOTATTR_SHAPE_PAUSE
#define HU3D_MOTATTR_SHAPE_PAUSE (HU3D_MOTATTR | (1 << 7))
#endif
#ifndef HU3D_MOTATTR_SHAPE_REV
#define HU3D_MOTATTR_SHAPE_REV (HU3D_MOTATTR | (1 << 8))
#endif
#ifndef HU3D_MOTATTR_SHIFT_LOOP
#define HU3D_MOTATTR_SHIFT_LOOP (HU3D_MOTATTR | (1 << 3))
#endif
#ifndef HU3D_MOTATTR_SHIFT_PAUSE
#define HU3D_MOTATTR_SHIFT_PAUSE (HU3D_MOTATTR | (1 << 4))
#endif
#ifndef HU3D_MOTATTR_SHIFT_REV
#define HU3D_MOTATTR_SHIFT_REV (HU3D_MOTATTR | (1 << 5))
#endif
#ifndef HU3D_MOTION_MAX
#define HU3D_MOTION_MAX 384
#endif
#ifndef HU3D_PARMANID_NONE
#define HU3D_PARMANID_NONE -1
#endif
#ifndef HU3D_PARMAN_ATTR_NONE
#define HU3D_PARMAN_ATTR_NONE 0
#endif
#ifndef HU3D_PARMAN_ATTR_PAUSE
#define HU3D_PARMAN_ATTR_PAUSE (1 << 7)
#endif
#ifndef HU3D_PARMAN_ATTR_RANDANGLE
#define HU3D_PARMAN_ATTR_RANDANGLE (1 << 8)
#endif
#ifndef HU3D_PARMAN_ATTR_RANDCOLOR
#define HU3D_PARMAN_ATTR_RANDCOLOR (1 << 11)
#endif
#ifndef HU3D_PARMAN_ATTR_RANDSCALE70
#define HU3D_PARMAN_ATTR_RANDSCALE70 (1 << 5)
#endif
#ifndef HU3D_PARMAN_ATTR_RANDSCALE90
#define HU3D_PARMAN_ATTR_RANDSCALE90 (1 << 4)
#endif
#ifndef HU3D_PARMAN_ATTR_RANDSPEED100
#define HU3D_PARMAN_ATTR_RANDSPEED100 (1 << 3)
#endif
#ifndef HU3D_PARMAN_ATTR_RANDSPEED70
#define HU3D_PARMAN_ATTR_RANDSPEED70 (1 << 2)
#endif
#ifndef HU3D_PARMAN_ATTR_RANDSPEED90
#define HU3D_PARMAN_ATTR_RANDSPEED90 (1 << 1)
#endif
#ifndef HU3D_PARMAN_ATTR_RANDTIME70
#define HU3D_PARMAN_ATTR_RANDTIME70 (1 << 11)
#endif
#ifndef HU3D_PARMAN_ATTR_RANDTIME90
#define HU3D_PARMAN_ATTR_RANDTIME90 (1 << 10)
#endif
#ifndef HU3D_PARMAN_ATTR_SCALEJITTER
#define HU3D_PARMAN_ATTR_SCALEJITTER (1 << 6)
#endif
#ifndef HU3D_PARMAN_ATTR_SETCOLOR
#define HU3D_PARMAN_ATTR_SETCOLOR (1 << 12)
#endif
#ifndef HU3D_PARMAN_ATTR_TIMEUP
#define HU3D_PARMAN_ATTR_TIMEUP (1 << 0)
#endif
#ifndef HU3D_PARMAN_ATTR_VACUUM
#define HU3D_PARMAN_ATTR_VACUUM (1 << 9)
#endif
#ifndef HU3D_PARMAN_MAX
#define HU3D_PARMAN_MAX 64
#endif
#ifndef HU3D_PARTICLE_ATTR_ANIMON
#define HU3D_PARTICLE_ATTR_ANIMON (1 << 3)
#endif
#ifndef HU3D_PARTICLE_ATTR_NONE
#define HU3D_PARTICLE_ATTR_NONE 0
#endif
#ifndef HU3D_PARTICLE_ATTR_RESETCNT
#define HU3D_PARTICLE_ATTR_RESETCNT (1 << 0)
#endif
#ifndef HU3D_PARTICLE_ATTR_SCALEY
#define HU3D_PARTICLE_ATTR_SCALEY (1 << 2)
#endif
#ifndef HU3D_PARTICLE_ATTR_STOPCNT
#define HU3D_PARTICLE_ATTR_STOPCNT (1 << 1)
#endif
#ifndef HU3D_PARTICLE_BLEND_ADDCOL
#define HU3D_PARTICLE_BLEND_ADDCOL 1
#endif
#ifndef HU3D_PARTICLE_BLEND_INVCOL
#define HU3D_PARTICLE_BLEND_INVCOL 2
#endif
#ifndef HU3D_PARTICLE_BLEND_NORMAL
#define HU3D_PARTICLE_BLEND_NORMAL 0
#endif
#ifndef HU3D_PROJID_NONE
#define HU3D_PROJID_NONE -1
#endif
#ifndef HU3D_REFLECT_TYPE_GROUND
#define HU3D_REFLECT_TYPE_GROUND 1
#endif
#ifndef HU3D_REFLECT_TYPE_LAND
#define HU3D_REFLECT_TYPE_LAND 4
#endif
#ifndef HU3D_REFLECT_TYPE_METAL
#define HU3D_REFLECT_TYPE_METAL 0
#endif
#ifndef HU3D_REFLECT_TYPE_NONE
#define HU3D_REFLECT_TYPE_NONE -1
#endif
#ifndef HU3D_REFLECT_TYPE_OCEAN
#define HU3D_REFLECT_TYPE_OCEAN 3
#endif
#ifndef HU3D_REFLECT_TYPE_ROOM
#define HU3D_REFLECT_TYPE_ROOM 2
#endif
#ifndef HU3D_TEXANIM_MAX
#define HU3D_TEXANIM_MAX 256
#endif
#ifndef HU3D_TEXSCROLL_MAX
#define HU3D_TEXSCROLL_MAX 16
#endif
#ifndef HU3D_TEXSCR_ATTR_NONE
#define HU3D_TEXSCR_ATTR_NONE 0
#endif
#ifndef HU3D_TEXSCR_ATTR_PAUSEDISABLE
#define HU3D_TEXSCR_ATTR_PAUSEDISABLE (1 << 3)
#endif
#ifndef HU3D_TEXSCR_ATTR_POSMOVE
#define HU3D_TEXSCR_ATTR_POSMOVE (1 << 0)
#endif
#ifndef HU3D_TEXSCR_ATTR_ROTMOVE
#define HU3D_TEXSCR_ATTR_ROTMOVE (1 << 1)
#endif
#ifndef HU3D_TEXSCR_ATTR_SCALEMOVE
#define HU3D_TEXSCR_ATTR_SCALEMOVE (1 << 2)
#endif
#ifndef HU3D_WATER_ANIM_NONE
#define HU3D_WATER_ANIM_NONE ((ANIMDATA *)1)
#endif
#ifndef HU3D_WAVE_MAX
#define HU3D_WAVE_MAX 32
#endif
#ifndef HUWIN_SPEAKER_HEIHO
#define HUWIN_SPEAKER_HEIHO 9
#endif
#ifndef HUWIN_SPEAKER_SUN
#define HUWIN_SPEAKER_SUN 6
#endif
#ifndef HU_DATANUM_NONE
#define HU_DATANUM_NONE -1
#endif
#ifndef MGPLAYER_ACTFLAG_WALK
#define MGPLAYER_ACTFLAG_WALK (1 << 0)
#endif
#ifndef MGPLAYER_ATTR_ANGLELOCK
#define MGPLAYER_ATTR_ANGLELOCK (1 << 8)
#endif
#ifndef MGPLAYER_ATTR_COMSTK
#define MGPLAYER_ATTR_COMSTK (1 << 0)
#endif
#ifndef MGPLAYER_ATTR_MOVEOFF
#define MGPLAYER_ATTR_MOVEOFF (1 << 9)
#endif
#ifndef MGPLAYER_MODE_MAX
#define MGPLAYER_MODE_MAX 18
#endif
#ifndef MGPLAYER_MODE_PUNCH
#define MGPLAYER_MODE_PUNCH 3
#endif
#ifndef MGPLAYER_MODE_WALK
#define MGPLAYER_MODE_WALK 0
#endif
#ifndef MGPLAYER_STUN_HIT
#define MGPLAYER_STUN_HIT 1
#endif
#ifndef MGPLAYER_STUN_KNOCKBACK
#define MGPLAYER_STUN_KNOCKBACK 2
#endif
#ifndef MGSEQ_MODE_FADEIN
#define MGSEQ_MODE_FADEIN 2
#endif
#ifndef MGSEQ_MODE_FINISH
#define MGSEQ_MODE_FINISH 6
#endif
#ifndef MGSEQ_MODE_MAIN
#define MGSEQ_MODE_MAIN 5
#endif
#ifndef MGSEQ_MODE_PREWIN
#define MGSEQ_MODE_PREWIN 7
#endif
#ifndef MGSEQ_MODE_START
#define MGSEQ_MODE_START 3
#endif
#ifndef MGSEQ_MODE_WINNER
#define MGSEQ_MODE_WINNER 8
#endif
#ifndef MSM_SE_BRD00_142
#define MSM_SE_BRD00_142 1146
#endif
#ifndef MSM_SE_BRD00_17
#define MSM_SE_BRD00_17 1021
#endif
#ifndef MSM_SE_BRD00_36
#define MSM_SE_BRD00_36 1040
#endif
#ifndef MSM_SE_BRD00_40
#define MSM_SE_BRD00_40 1044
#endif
#ifndef MSM_SE_CHARVOICE_DAISY
#define MSM_SE_CHARVOICE_DAISY 477
#endif
#ifndef MSM_SE_CHARVOICE_KINOPIKO
#define MSM_SE_CHARVOICE_KINOPIKO 525
#endif
#ifndef MSM_SE_CHARVOICE_KINOPIO
#define MSM_SE_CHARVOICE_KINOPIO 501
#endif
#ifndef MSM_SE_CHARVOICE_LUIGI
#define MSM_SE_CHARVOICE_LUIGI 549
#endif
#ifndef MSM_SE_CHARVOICE_MARIO
#define MSM_SE_CHARVOICE_MARIO 573
#endif
#ifndef MSM_SE_CHARVOICE_MINIKOOPAR
#define MSM_SE_CHARVOICE_MINIKOOPAR 669
#endif
#ifndef MSM_SE_CHARVOICE_PEACH
#define MSM_SE_CHARVOICE_PEACH 693
#endif
#ifndef MSM_SE_CHARVOICE_TERESA
#define MSM_SE_CHARVOICE_TERESA 717
#endif
#ifndef MSM_SE_CHARVOICE_WALUIGI
#define MSM_SE_CHARVOICE_WALUIGI 765
#endif
#ifndef MSM_SE_CHARVOICE_WARIO
#define MSM_SE_CHARVOICE_WARIO 741
#endif
#ifndef MSM_SE_CHARVOICE_YOSHI
#define MSM_SE_CHARVOICE_YOSHI 789
#endif
#ifndef MSM_SE_CMN_02
#define MSM_SE_CMN_02 1
#endif
#ifndef MSM_SE_CMN_03
#define MSM_SE_CMN_03 2
#endif
#ifndef MSM_SE_CMN_04
#define MSM_SE_CMN_04 3
#endif
#ifndef MSM_SE_CMN_05
#define MSM_SE_CMN_05 4
#endif
#ifndef MSM_SE_CMN_08
#define MSM_SE_CMN_08 7
#endif
#ifndef MSM_SE_CMN_15
#define MSM_SE_CMN_15 14
#endif
#ifndef MSM_SE_GUIDE_36
#define MSM_SE_GUIDE_36 960
#endif
#ifndef MSM_SE_GUIDE_37
#define MSM_SE_GUIDE_37 961
#endif
#ifndef OM_CAMERAMOVE_COS
#define OM_CAMERAMOVE_COS 1
#endif
#ifndef OM_CAMERAMOVE_COSSIN
#define OM_CAMERAMOVE_COSSIN 2
#endif
#ifndef OM_CAMERAMOVE_LINEAR
#define OM_CAMERAMOVE_LINEAR 2
#endif
#ifndef OM_CAMERAMOVE_SIMPLE
#define OM_CAMERAMOVE_SIMPLE 0
#endif
#ifndef OM_CAMERA_SINGLE
#define OM_CAMERA_SINGLE 0x10000
#endif
#ifndef OM_GRP_MAX
#define OM_GRP_MAX 10
#endif
#ifndef OM_GRP_NONE
#define OM_GRP_NONE -1
#endif
#ifndef OM_OBJ_NONE
#define OM_OBJ_NONE -1
#endif
#ifndef OM_OUTVIEW_PRIO
#define OM_OUTVIEW_PRIO 32730
#endif
#ifndef OM_STAT_40
#define OM_STAT_40 (1 << 6)
#endif
#ifndef OM_STAT_ACTIVE
#define OM_STAT_ACTIVE (1 << 2)
#endif
#ifndef OM_STAT_DISABLED
#define OM_STAT_DISABLED (1 << 1)
#endif
#ifndef OM_STAT_MODELPAUSE
#define OM_STAT_MODELPAUSE (1 << 8)
#endif
#ifndef OM_STAT_NOPAUSE
#define OM_STAT_NOPAUSE (1 << 5)
#endif
#ifndef OM_STAT_PAUSED
#define OM_STAT_PAUSED (1 << 4)
#endif
#ifndef OM_STAT_SPRPAUSE
#define OM_STAT_SPRPAUSE (1 << 7)
#endif
#ifndef omObjGetDataAs
#define omObjGetDataAs(obj, type) ((type *)((obj)->data))
#endif
/* degrees; shopevent.c and the MP4 boards use it (the decomp's headers no longer have it) */
#ifndef HuAtan
#define HuAtan(y, x) (180.0*(atan2((y), (x)) / M_PI))
#endif
#ifndef PAD_BUTTON_TRIGGER_L
#define PAD_BUTTON_TRIGGER_L 0x4000
#endif
#ifndef PAD_BUTTON_TRIGGER_R
#define PAD_BUTTON_TRIGGER_R 0x2000
#endif

/* data directories: datadir_enum.h keeps only the indices */
#ifndef DATA_actman
#define DATA_actman (_actman << 16)
#endif
#ifndef DATA_bbattle
#define DATA_bbattle (_bbattle << 16)
#endif
#ifndef DATA_bdemo
#define DATA_bdemo (_bdemo << 16)
#endif
#ifndef DATA_blast5
#define DATA_blast5 (_blast5 << 16)
#endif
#ifndef DATA_bmasu
#define DATA_bmasu (_bmasu << 16)
#endif
#ifndef DATA_board
#define DATA_board (_board << 16)
#endif
#ifndef DATA_board_us
#define DATA_board_us (_board_us << 16)
#endif
#ifndef DATA_bpause
#define DATA_bpause (_bpause << 16)
#endif
#ifndef DATA_bpause6
#define DATA_bpause6 (_bpause6 << 16)
#endif
#ifndef DATA_bpause6_us
#define DATA_bpause6_us (_bpause6_us << 16)
#endif
#ifndef DATA_bsingle
#define DATA_bsingle (_bsingle << 16)
#endif
#ifndef DATA_btutorial
#define DATA_btutorial (_btutorial << 16)
#endif
#ifndef DATA_capsule
#define DATA_capsule (_capsule << 16)
#endif
#ifndef DATA_capsulechar0
#define DATA_capsulechar0 (_capsulechar0 << 16)
#endif
#ifndef DATA_capsulechar1
#define DATA_capsulechar1 (_capsulechar1 << 16)
#endif
#ifndef DATA_capsulechar2
#define DATA_capsulechar2 (_capsulechar2 << 16)
#endif
#ifndef DATA_capsulechar3
#define DATA_capsulechar3 (_capsulechar3 << 16)
#endif
#ifndef DATA_capsulechar4
#define DATA_capsulechar4 (_capsulechar4 << 16)
#endif
#ifndef DATA_capsulemesj
#define DATA_capsulemesj (_capsulemesj << 16)
#endif
#ifndef DATA_capsuleshop
#define DATA_capsuleshop (_capsuleshop << 16)
#endif
#ifndef DATA_daisy
#define DATA_daisy (_daisy << 16)
#endif
#ifndef DATA_daisymdl0
#define DATA_daisymdl0 (_daisymdl0 << 16)
#endif
#ifndef DATA_daisymdl1
#define DATA_daisymdl1 (_daisymdl1 << 16)
#endif
#ifndef DATA_daisymdl2
#define DATA_daisymdl2 (_daisymdl2 << 16)
#endif
#ifndef DATA_daisymdl3
#define DATA_daisymdl3 (_daisymdl3 << 16)
#endif
#ifndef DATA_daisymot
#define DATA_daisymot (_daisymot << 16)
#endif
#ifndef DATA_decathlon
#define DATA_decathlon (_decathlon << 16)
#endif
#ifndef DATA_donkey
#define DATA_donkey (_donkey << 16)
#endif
#ifndef DATA_donkeymdl0
#define DATA_donkeymdl0 (_donkeymdl0 << 16)
#endif
#ifndef DATA_donkeymdl1
#define DATA_donkeymdl1 (_donkeymdl1 << 16)
#endif
#ifndef DATA_donkeymdl2
#define DATA_donkeymdl2 (_donkeymdl2 << 16)
#endif
#ifndef DATA_donkeymdl3
#define DATA_donkeymdl3 (_donkeymdl3 << 16)
#endif
#ifndef DATA_donkeymot
#define DATA_donkeymot (_donkeymot << 16)
#endif
#ifndef DATA_effect
#define DATA_effect (_effect << 16)
#endif
#ifndef DATA_ending
#define DATA_ending (_ending << 16)
#endif
#ifndef DATA_filesel
#define DATA_filesel (_filesel << 16)
#endif
#ifndef DATA_gamemes
#define DATA_gamemes (_gamemes << 16)
#endif
#ifndef DATA_guide
#define DATA_guide (_guide << 16)
#endif
#ifndef DATA_inst
#define DATA_inst (_inst << 16)
#endif
#ifndef DATA_instfont
#define DATA_instfont (_instfont << 16)
#endif
#ifndef DATA_instpic
#define DATA_instpic (_instpic << 16)
#endif
#ifndef DATA_ishi
#define DATA_ishi (_ishi << 16)
#endif
#ifndef DATA_kinopiko
#define DATA_kinopiko (_kinopiko << 16)
#endif
#ifndef DATA_kinopikomdl0
#define DATA_kinopikomdl0 (_kinopikomdl0 << 16)
#endif
#ifndef DATA_kinopikomdl1
#define DATA_kinopikomdl1 (_kinopikomdl1 << 16)
#endif
#ifndef DATA_kinopikomdl2
#define DATA_kinopikomdl2 (_kinopikomdl2 << 16)
#endif
#ifndef DATA_kinopikomdl3
#define DATA_kinopikomdl3 (_kinopikomdl3 << 16)
#endif
#ifndef DATA_kinopikomot
#define DATA_kinopikomot (_kinopikomot << 16)
#endif
#ifndef DATA_kinopio
#define DATA_kinopio (_kinopio << 16)
#endif
#ifndef DATA_kinopiomdl0
#define DATA_kinopiomdl0 (_kinopiomdl0 << 16)
#endif
#ifndef DATA_kinopiomdl1
#define DATA_kinopiomdl1 (_kinopiomdl1 << 16)
#endif
#ifndef DATA_kinopiomdl2
#define DATA_kinopiomdl2 (_kinopiomdl2 << 16)
#endif
#ifndef DATA_kinopiomdl3
#define DATA_kinopiomdl3 (_kinopiomdl3 << 16)
#endif
#ifndef DATA_kinopiomot
#define DATA_kinopiomot (_kinopiomot << 16)
#endif
#ifndef DATA_luigi
#define DATA_luigi (_luigi << 16)
#endif
#ifndef DATA_luigimdl0
#define DATA_luigimdl0 (_luigimdl0 << 16)
#endif
#ifndef DATA_luigimdl1
#define DATA_luigimdl1 (_luigimdl1 << 16)
#endif
#ifndef DATA_luigimdl2
#define DATA_luigimdl2 (_luigimdl2 << 16)
#endif
#ifndef DATA_luigimdl3
#define DATA_luigimdl3 (_luigimdl3 << 16)
#endif
#ifndef DATA_luigimot
#define DATA_luigimot (_luigimot << 16)
#endif
#ifndef DATA_m601
#define DATA_m601 (_m601 << 16)
#endif
#ifndef DATA_m602
#define DATA_m602 (_m602 << 16)
#endif
#ifndef DATA_m603
#define DATA_m603 (_m603 << 16)
#endif
#ifndef DATA_m604
#define DATA_m604 (_m604 << 16)
#endif
#ifndef DATA_m605
#define DATA_m605 (_m605 << 16)
#endif
#ifndef DATA_m606
#define DATA_m606 (_m606 << 16)
#endif
#ifndef DATA_m607
#define DATA_m607 (_m607 << 16)
#endif
#ifndef DATA_m608
#define DATA_m608 (_m608 << 16)
#endif
#ifndef DATA_m609
#define DATA_m609 (_m609 << 16)
#endif
#ifndef DATA_m610
#define DATA_m610 (_m610 << 16)
#endif
#ifndef DATA_m611
#define DATA_m611 (_m611 << 16)
#endif
#ifndef DATA_m612
#define DATA_m612 (_m612 << 16)
#endif
#ifndef DATA_m613
#define DATA_m613 (_m613 << 16)
#endif
#ifndef DATA_m614
#define DATA_m614 (_m614 << 16)
#endif
#ifndef DATA_m615
#define DATA_m615 (_m615 << 16)
#endif
#ifndef DATA_m616
#define DATA_m616 (_m616 << 16)
#endif
#ifndef DATA_m617
#define DATA_m617 (_m617 << 16)
#endif
#ifndef DATA_m618
#define DATA_m618 (_m618 << 16)
#endif
#ifndef DATA_m619
#define DATA_m619 (_m619 << 16)
#endif
#ifndef DATA_m620
#define DATA_m620 (_m620 << 16)
#endif
#ifndef DATA_m621
#define DATA_m621 (_m621 << 16)
#endif
#ifndef DATA_m622
#define DATA_m622 (_m622 << 16)
#endif
#ifndef DATA_m623
#define DATA_m623 (_m623 << 16)
#endif
#ifndef DATA_m624
#define DATA_m624 (_m624 << 16)
#endif
#ifndef DATA_m625
#define DATA_m625 (_m625 << 16)
#endif
#ifndef DATA_m626
#define DATA_m626 (_m626 << 16)
#endif
#ifndef DATA_m627
#define DATA_m627 (_m627 << 16)
#endif
#ifndef DATA_m628
#define DATA_m628 (_m628 << 16)
#endif
#ifndef DATA_m629
#define DATA_m629 (_m629 << 16)
#endif
#ifndef DATA_m630
#define DATA_m630 (_m630 << 16)
#endif
#ifndef DATA_m631
#define DATA_m631 (_m631 << 16)
#endif
#ifndef DATA_m632
#define DATA_m632 (_m632 << 16)
#endif
#ifndef DATA_m633
#define DATA_m633 (_m633 << 16)
#endif
#ifndef DATA_m634
#define DATA_m634 (_m634 << 16)
#endif
#ifndef DATA_m635
#define DATA_m635 (_m635 << 16)
#endif
#ifndef DATA_m636
#define DATA_m636 (_m636 << 16)
#endif
#ifndef DATA_m637
#define DATA_m637 (_m637 << 16)
#endif
#ifndef DATA_m638
#define DATA_m638 (_m638 << 16)
#endif
#ifndef DATA_m639
#define DATA_m639 (_m639 << 16)
#endif
#ifndef DATA_m640
#define DATA_m640 (_m640 << 16)
#endif
#ifndef DATA_m641
#define DATA_m641 (_m641 << 16)
#endif
#ifndef DATA_m642
#define DATA_m642 (_m642 << 16)
#endif
#ifndef DATA_m643
#define DATA_m643 (_m643 << 16)
#endif
#ifndef DATA_m644
#define DATA_m644 (_m644 << 16)
#endif
#ifndef DATA_m645
#define DATA_m645 (_m645 << 16)
#endif
#ifndef DATA_m646
#define DATA_m646 (_m646 << 16)
#endif
#ifndef DATA_m647
#define DATA_m647 (_m647 << 16)
#endif
#ifndef DATA_m648
#define DATA_m648 (_m648 << 16)
#endif
#ifndef DATA_m649
#define DATA_m649 (_m649 << 16)
#endif
#ifndef DATA_m650
#define DATA_m650 (_m650 << 16)
#endif
#ifndef DATA_m651
#define DATA_m651 (_m651 << 16)
#endif
#ifndef DATA_m652
#define DATA_m652 (_m652 << 16)
#endif
#ifndef DATA_m653
#define DATA_m653 (_m653 << 16)
#endif
#ifndef DATA_m654
#define DATA_m654 (_m654 << 16)
#endif
#ifndef DATA_m655
#define DATA_m655 (_m655 << 16)
#endif
#ifndef DATA_m656
#define DATA_m656 (_m656 << 16)
#endif
#ifndef DATA_m657
#define DATA_m657 (_m657 << 16)
#endif
#ifndef DATA_m658
#define DATA_m658 (_m658 << 16)
#endif
#ifndef DATA_m659
#define DATA_m659 (_m659 << 16)
#endif
#ifndef DATA_m660
#define DATA_m660 (_m660 << 16)
#endif
#ifndef DATA_m661
#define DATA_m661 (_m661 << 16)
#endif
#ifndef DATA_m662
#define DATA_m662 (_m662 << 16)
#endif
#ifndef DATA_m663
#define DATA_m663 (_m663 << 16)
#endif
#ifndef DATA_m664
#define DATA_m664 (_m664 << 16)
#endif
#ifndef DATA_m665
#define DATA_m665 (_m665 << 16)
#endif
#ifndef DATA_m666
#define DATA_m666 (_m666 << 16)
#endif
#ifndef DATA_m667
#define DATA_m667 (_m667 << 16)
#endif
#ifndef DATA_m668
#define DATA_m668 (_m668 << 16)
#endif
#ifndef DATA_m669
#define DATA_m669 (_m669 << 16)
#endif
#ifndef DATA_m670
#define DATA_m670 (_m670 << 16)
#endif
#ifndef DATA_m671
#define DATA_m671 (_m671 << 16)
#endif
#ifndef DATA_m672
#define DATA_m672 (_m672 << 16)
#endif
#ifndef DATA_m673
#define DATA_m673 (_m673 << 16)
#endif
#ifndef DATA_m674
#define DATA_m674 (_m674 << 16)
#endif
#ifndef DATA_m675
#define DATA_m675 (_m675 << 16)
#endif
#ifndef DATA_m676
#define DATA_m676 (_m676 << 16)
#endif
#ifndef DATA_m677
#define DATA_m677 (_m677 << 16)
#endif
#ifndef DATA_m678
#define DATA_m678 (_m678 << 16)
#endif
#ifndef DATA_m679
#define DATA_m679 (_m679 << 16)
#endif
#ifndef DATA_m680
#define DATA_m680 (_m680 << 16)
#endif
#ifndef DATA_m681
#define DATA_m681 (_m681 << 16)
#endif
#ifndef DATA_m699
#define DATA_m699 (_m699 << 16)
#endif
#ifndef DATA_mario
#define DATA_mario (_mario << 16)
#endif
#ifndef DATA_mariomdl0
#define DATA_mariomdl0 (_mariomdl0 << 16)
#endif
#ifndef DATA_mariomdl1
#define DATA_mariomdl1 (_mariomdl1 << 16)
#endif
#ifndef DATA_mariomdl2
#define DATA_mariomdl2 (_mariomdl2 << 16)
#endif
#ifndef DATA_mariomdl3
#define DATA_mariomdl3 (_mariomdl3 << 16)
#endif
#ifndef DATA_mariomot
#define DATA_mariomot (_mariomot << 16)
#endif
#ifndef DATA_mdbank
#define DATA_mdbank (_mdbank << 16)
#endif
#ifndef DATA_mdmic
#define DATA_mdmic (_mdmic << 16)
#endif
#ifndef DATA_mdmini
#define DATA_mdmini (_mdmini << 16)
#endif
#ifndef DATA_mdparty
#define DATA_mdparty (_mdparty << 16)
#endif
#ifndef DATA_mdpresult
#define DATA_mdpresult (_mdpresult << 16)
#endif
#ifndef DATA_mdsel
#define DATA_mdsel (_mdsel << 16)
#endif
#ifndef DATA_mdsing
#define DATA_mdsing (_mdsing << 16)
#endif
#ifndef DATA_mgconst
#define DATA_mgconst (_mgconst << 16)
#endif
#ifndef DATA_mgmbattle
#define DATA_mgmbattle (_mgmbattle << 16)
#endif
#ifndef DATA_mgmbingo
#define DATA_mgmbingo (_mgmbingo << 16)
#endif
#ifndef DATA_mgmdecathlon
#define DATA_mgmdecathlon (_mgmdecathlon << 16)
#endif
#ifndef DATA_mgmfree
#define DATA_mgmfree (_mgmfree << 16)
#endif
#ifndef DATA_mgmrensho
#define DATA_mgmrensho (_mgmrensho << 16)
#endif
#ifndef DATA_mgmtournament
#define DATA_mgmtournament (_mgmtournament << 16)
#endif
#ifndef DATA_micquiz
#define DATA_micquiz (_micquiz << 16)
#endif
#ifndef DATA_micquizdata
#define DATA_micquizdata (_micquizdata << 16)
#endif
#ifndef DATA_micquizishi
#define DATA_micquizishi (_micquizishi << 16)
#endif
#ifndef DATA_micquizmyoko
#define DATA_micquizmyoko (_micquizmyoko << 16)
#endif
#ifndef DATA_micquizohde
#define DATA_micquizohde (_micquizohde << 16)
#endif
#ifndef DATA_mikeact
#define DATA_mikeact (_mikeact << 16)
#endif
#ifndef DATA_minikoopa
#define DATA_minikoopa (_minikoopa << 16)
#endif
#ifndef DATA_minikoopaB
#define DATA_minikoopaB (_minikoopaB << 16)
#endif
#ifndef DATA_minikoopaBmdl0
#define DATA_minikoopaBmdl0 (_minikoopaBmdl0 << 16)
#endif
#ifndef DATA_minikoopaBmdl1
#define DATA_minikoopaBmdl1 (_minikoopaBmdl1 << 16)
#endif
#ifndef DATA_minikoopaBmdl2
#define DATA_minikoopaBmdl2 (_minikoopaBmdl2 << 16)
#endif
#ifndef DATA_minikoopaBmdl3
#define DATA_minikoopaBmdl3 (_minikoopaBmdl3 << 16)
#endif
#ifndef DATA_minikoopaG
#define DATA_minikoopaG (_minikoopaG << 16)
#endif
#ifndef DATA_minikoopaGmdl0
#define DATA_minikoopaGmdl0 (_minikoopaGmdl0 << 16)
#endif
#ifndef DATA_minikoopaGmdl1
#define DATA_minikoopaGmdl1 (_minikoopaGmdl1 << 16)
#endif
#ifndef DATA_minikoopaGmdl2
#define DATA_minikoopaGmdl2 (_minikoopaGmdl2 << 16)
#endif
#ifndef DATA_minikoopaGmdl3
#define DATA_minikoopaGmdl3 (_minikoopaGmdl3 << 16)
#endif
#ifndef DATA_minikoopaR
#define DATA_minikoopaR (_minikoopaR << 16)
#endif
#ifndef DATA_minikoopaRmdl0
#define DATA_minikoopaRmdl0 (_minikoopaRmdl0 << 16)
#endif
#ifndef DATA_minikoopaRmdl1
#define DATA_minikoopaRmdl1 (_minikoopaRmdl1 << 16)
#endif
#ifndef DATA_minikoopaRmdl2
#define DATA_minikoopaRmdl2 (_minikoopaRmdl2 << 16)
#endif
#ifndef DATA_minikoopaRmdl3
#define DATA_minikoopaRmdl3 (_minikoopaRmdl3 << 16)
#endif
#ifndef DATA_minikoopamdl0
#define DATA_minikoopamdl0 (_minikoopamdl0 << 16)
#endif
#ifndef DATA_minikoopamdl1
#define DATA_minikoopamdl1 (_minikoopamdl1 << 16)
#endif
#ifndef DATA_minikoopamdl2
#define DATA_minikoopamdl2 (_minikoopamdl2 << 16)
#endif
#ifndef DATA_minikoopamdl3
#define DATA_minikoopamdl3 (_minikoopamdl3 << 16)
#endif
#ifndef DATA_minikoopamot
#define DATA_minikoopamot (_minikoopamot << 16)
#endif
#ifndef DATA_miraclebook
#define DATA_miraclebook (_miraclebook << 16)
#endif
#ifndef DATA_option
#define DATA_option (_option << 16)
#endif
#ifndef DATA_partyresult
#define DATA_partyresult (_partyresult << 16)
#endif
#ifndef DATA_peach
#define DATA_peach (_peach << 16)
#endif
#ifndef DATA_peachmdl0
#define DATA_peachmdl0 (_peachmdl0 << 16)
#endif
#ifndef DATA_peachmdl1
#define DATA_peachmdl1 (_peachmdl1 << 16)
#endif
#ifndef DATA_peachmdl2
#define DATA_peachmdl2 (_peachmdl2 << 16)
#endif
#ifndef DATA_peachmdl3
#define DATA_peachmdl3 (_peachmdl3 << 16)
#endif
#ifndef DATA_peachmot
#define DATA_peachmot (_peachmot << 16)
#endif
#ifndef DATA_result
#define DATA_result (_result << 16)
#endif
#ifndef DATA_s01
#define DATA_s01 (_s01 << 16)
#endif
#ifndef DATA_s02
#define DATA_s02 (_s02 << 16)
#endif
#ifndef DATA_s03
#define DATA_s03 (_s03 << 16)
#endif
#ifndef DATA_saf
#define DATA_saf (_saf << 16)
#endif
#ifndef DATA_sample
#define DATA_sample (_sample << 16)
#endif
#ifndef DATA_selmenu
#define DATA_selmenu (_selmenu << 16)
#endif
#ifndef DATA_staff
#define DATA_staff (_staff << 16)
#endif
#ifndef DATA_storyresult
#define DATA_storyresult (_storyresult << 16)
#endif
#ifndef DATA_teresa
#define DATA_teresa (_teresa << 16)
#endif
#ifndef DATA_teresamdl0
#define DATA_teresamdl0 (_teresamdl0 << 16)
#endif
#ifndef DATA_teresamdl1
#define DATA_teresamdl1 (_teresamdl1 << 16)
#endif
#ifndef DATA_teresamdl2
#define DATA_teresamdl2 (_teresamdl2 << 16)
#endif
#ifndef DATA_teresamdl3
#define DATA_teresamdl3 (_teresamdl3 << 16)
#endif
#ifndef DATA_teresamot
#define DATA_teresamot (_teresamot << 16)
#endif
#ifndef DATA_title
#define DATA_title (_title << 16)
#endif
#ifndef DATA_ttwars
#define DATA_ttwars (_ttwars << 16)
#endif
#ifndef DATA_w01
#define DATA_w01 (_w01 << 16)
#endif
#ifndef DATA_w01n
#define DATA_w01n (_w01n << 16)
#endif
#ifndef DATA_w02
#define DATA_w02 (_w02 << 16)
#endif
#ifndef DATA_w02n
#define DATA_w02n (_w02n << 16)
#endif
#ifndef DATA_w03
#define DATA_w03 (_w03 << 16)
#endif
#ifndef DATA_w03n
#define DATA_w03n (_w03n << 16)
#endif
#ifndef DATA_w04
#define DATA_w04 (_w04 << 16)
#endif
#ifndef DATA_w04n
#define DATA_w04n (_w04n << 16)
#endif
#ifndef DATA_w05
#define DATA_w05 (_w05 << 16)
#endif
#ifndef DATA_w05n
#define DATA_w05n (_w05n << 16)
#endif
#ifndef DATA_w06
#define DATA_w06 (_w06 << 16)
#endif
#ifndef DATA_w06n
#define DATA_w06n (_w06n << 16)
#endif
#ifndef DATA_w10
#define DATA_w10 (_w10 << 16)
#endif
#ifndef DATA_w10n
#define DATA_w10n (_w10n << 16)
#endif
#ifndef DATA_w11
#define DATA_w11 (_w11 << 16)
#endif
#ifndef DATA_waluigi
#define DATA_waluigi (_waluigi << 16)
#endif
#ifndef DATA_waluigimdl0
#define DATA_waluigimdl0 (_waluigimdl0 << 16)
#endif
#ifndef DATA_waluigimdl1
#define DATA_waluigimdl1 (_waluigimdl1 << 16)
#endif
#ifndef DATA_waluigimdl2
#define DATA_waluigimdl2 (_waluigimdl2 << 16)
#endif
#ifndef DATA_waluigimdl3
#define DATA_waluigimdl3 (_waluigimdl3 << 16)
#endif
#ifndef DATA_waluigimot
#define DATA_waluigimot (_waluigimot << 16)
#endif
#ifndef DATA_wario
#define DATA_wario (_wario << 16)
#endif
#ifndef DATA_wariomdl0
#define DATA_wariomdl0 (_wariomdl0 << 16)
#endif
#ifndef DATA_wariomdl1
#define DATA_wariomdl1 (_wariomdl1 << 16)
#endif
#ifndef DATA_wariomdl2
#define DATA_wariomdl2 (_wariomdl2 << 16)
#endif
#ifndef DATA_wariomdl3
#define DATA_wariomdl3 (_wariomdl3 << 16)
#endif
#ifndef DATA_wariomot
#define DATA_wariomot (_wariomot << 16)
#endif
#ifndef DATA_win
#define DATA_win (_win << 16)
#endif
#ifndef DATA_yoshi
#define DATA_yoshi (_yoshi << 16)
#endif
#ifndef DATA_yoshimdl0
#define DATA_yoshimdl0 (_yoshimdl0 << 16)
#endif
#ifndef DATA_yoshimdl1
#define DATA_yoshimdl1 (_yoshimdl1 << 16)
#endif
#ifndef DATA_yoshimdl2
#define DATA_yoshimdl2 (_yoshimdl2 << 16)
#endif
#ifndef DATA_yoshimdl3
#define DATA_yoshimdl3 (_yoshimdl3 << 16)
#endif
#ifndef DATA_yoshimot
#define DATA_yoshimot (_yoshimot << 16)
#endif

#endif
