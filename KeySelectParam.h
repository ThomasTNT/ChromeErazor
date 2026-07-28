#pragma once

#include "AE_EffectCB.h"
#include "AEFX_SuiteHelper.h"
#include "AE_EffectSuites.h"
#include "AE_Effect.h" 
#include "AE_EffectCBSuites.h"

#include "TTAEPluginParametersArbitrary.h"
#include "TTAEPluginFunctions.h"

#include "line.h"

namespace chrome {

const DRAWBOT_ColorRGBA COLOR_BLUE_ACTIVE = { 0.2f, 0.5f, 1.0f, 1.0f }; 
const DRAWBOT_ColorRGBA COLOR_ORANGE_ACTIVE = { 1.0f, 0.541f, 0.078f, 1.0f };
const DRAWBOT_ColorRGBA COLOR_RED_ACTIVE = { 0.90f, 0.88f, 0.07f, 1.0f };

const DRAWBOT_ColorRGBA COLOR_BACKGROUND_ACTIVE = { 0.3f, 0.3f, 0.3f, 1.0f };
const DRAWBOT_ColorRGBA COLOR_INACTIVE = { 0.6f, 0.6f, 0.6f, 1.0f };
const DRAWBOT_ColorRGBA COLOR_BACKGROUND_INACTIVE = { 0.1f, 0.1f, 0.1f, 1.0f };

const float BUTTON_WIDTH = 110.0f;
const float BUTTON_HEIGHT = 22.0f;
const float BUTTON_SPACE = 20.0f;

const DRAWBOT_ColorRGBA COLOR_LINE_BACKGOUND = { 0.2f, 0.5f, 1.0f, 1.0f };
const DRAWBOT_ColorRGBA COLOR_LINE_FOREGOUND = { 1.0f, 0.541f, 0.078f, 1.0f };



//*****************************************************************************
//*                           HistogramFrameCache                             *
//*                                                                           *
//*****************************************************************************
struct HistogramCache {
  A_long   Time = LONG_MIN;
  A_u_long Time_scale = ULONG_MAX;
  //uint32_t* HistogramData = nullptr;
  PF_Handle HistogramHandle = nullptr;
  unsigned int HistogramMax = 0;
  PF_Handle VectorscopeHandle = nullptr;
};


//*****************************************************************************
//*                        HistogramIterationContext                          *
//*                                                                           *
//*****************************************************************************
struct HistogramIterationContext {
  uint32_t * HistogramDataRef;
  unsigned int ChromaRes;
  const PF_SampPB * sampPB;   // PF_SampPB
  void*  sampleFunction;      // Pointer to the format depending sampling function
};

//*****************************************************************************
//*                             KeySelectArbData                              *
//*                                                                           *
//*                        container for arbitrary data                       *
//*                                                                           *
//* This is what belongs to a plug in instance. The C++ classes are uses      *
//* for all instances. So every persistant data there belongs to all          *
//* instances.                                                                *
//*****************************************************************************

//plain version
struct KeySelectArbData : public ArbData {

  static constexpr uint32_t KVERSION = 1;

  size_t FlattenSize() const;
  void Flatten(void * buffer) const;
  static void Unflatten(const void * buffer, KeySelectArbData& out);

  uint32_t Version = KVERSION;
  bool     DrawForeground = false;

  unsigned int NumberOfBackgroundPoints = 0;
  unsigned int NumberOfForegroundPoints = 0;

  PointData BackgroundPoints[MAX_POINTS];
  PointData ForegroundPoints[MAX_POINTS];
};


//*****************************************************************************
//*                             KeySelectParam                                *
//*                                                                           *
//*          class for the key select paramter to choose key areas            *
//*                                                                           *
//*****************************************************************************
const unsigned int FLATTEN_DATA_VERSION = 1;

class KeySelectParam : public TTAEPluginParamDiagram {
  
  public: 
    //constructor
    KeySelectParam(const std::string& name, const A_short id, const unsigned int width, const unsigned int height, const unsigned int chromaRes, const bool supervice = false);

    KeySelectParam(const KeySelectParam& other);
    KeySelectParam& operator=(const KeySelectParam&) = delete;
    KeySelectParam(KeySelectParam&&) noexcept = default;
    KeySelectParam& operator=(KeySelectParam&&) noexcept = default;

    std::unique_ptr<TTAEPluginParam> Clone() const override;

    unsigned int GetChromaRes() const; 

    //sets the working persistent memory 
    virtual PF_Err LoadArbData(ArbData* data);
    virtual PF_Err SaveArbData(ArbData* data) const;

    virtual PF_Err AllocateOwnMemory_dep(PF_InData	* const in_data, PF_OutData * const out_data) override;

    //called in smart render event
    PF_Err CalcChrominanceHist(PF_InData	* const in_data, PF_OutData * const out_data, PF_EffectWorld * const inputLayer, PF_SmartRenderExtra* extra);

    //drawing called by draw event
    virtual PF_Err Draw(PF_InData * const in_data, PF_OutData * const out_data, PF_EventExtra	* const event_extra) override;
    virtual PF_Err Click(PF_InData * const in_data, PF_OutData * const out_data, PF_EventExtra	* const event_extra) override;
    

    //calculations and processing
    const Line& GetBackgroundLine() const;
    const Line& GetForegroundLine() const;


    virtual std::string Print() const;

  protected:
    
    //handle Arbitrary Data
    //this is so to say the member data of plugin instance
    virtual size_t GetArbDataSize() const override;
    virtual PF_Err CreateArbData(void* buffer) const override;
    virtual PF_Err DisposeArbData(ArbData* data) const override;
    virtual PF_Err CopyArbData(const ArbData* src, ArbData* dst) const override;
    virtual A_u_long GetFlattenDataSize() const override;
   // virtual PF_Err SaveFlattenData(void* buffer) const;
   // virtual PF_Err LoadFlattenData(const void* buffer);

    virtual PF_ArbCompareResult CompareArbData(const ArbData* lhs, const ArbData* rhs) const;
    virtual PF_Err InterpolateArbData(const ArbData* dataA, const ArbData* dataB, A_FpLong fraction, ArbData* dataInter) const;

    //check if data are valid (for test and dev only)
    virtual bool IsArbDataMemoryValid(const void * const buffer) const;


  private:

    static PF_Err CalcHistogrammPixel8(void* interationValues, A_long x, A_long y, PF_Pixel* in, PF_Pixel* out);
    static PF_Err CalcHistogrammPixel16(void* interationValues, A_long x, A_long y, PF_Pixel16* in, PF_Pixel16* out);
    static PF_Err CalcHistogrammPixel32(void* interationValues, A_long x, A_long y, PF_PixelFloat* in, PF_PixelFloat* out);


    float CalcChromaImageScale(float percent, float value, const unsigned int histogramMax, const unsigned int * const histogram);
    PF_Pixel GetChromaHistPixelColor(const float value);

    //draw methods
    PF_Err DrawFrame(AEFX_SuiteScoper<DRAWBOT_SupplierSuite1>& supplierSuite,
                     AEFX_SuiteScoper<DRAWBOT_SurfaceSuite1>& surfaceSuite,
                     AEFX_SuiteScoper<DRAWBOT_PathSuite1> pathSuite,
                     DRAWBOT_SupplierRef supplierRef,
                     DRAWBOT_SurfaceRef surfaceRef,
                     const DRAWBOT_Rect32& rect);

    PF_Err DrawBackGroundLine(AEFX_SuiteScoper<DRAWBOT_SupplierSuite1>& supplierSuite,
                              AEFX_SuiteScoper<DRAWBOT_SurfaceSuite1>& surfaceSuite,
                              AEFX_SuiteScoper<DRAWBOT_PathSuite1> pathSuite,
                              DRAWBOT_SupplierRef supplierRef,
                              DRAWBOT_SurfaceRef surfaceRef);

    PF_Err DrawForeGroundLine(AEFX_SuiteScoper<DRAWBOT_SupplierSuite1>& supplierSuite,
                              AEFX_SuiteScoper<DRAWBOT_SurfaceSuite1>& surfaceSuite,
                              AEFX_SuiteScoper<DRAWBOT_PathSuite1> pathSuite,
                              DRAWBOT_SupplierRef supplierRef,
                              DRAWBOT_SurfaceRef surfaceRef);

    PF_Err DrawLine(AEFX_SuiteScoper<DRAWBOT_SupplierSuite1>& supplierSuite,
                    AEFX_SuiteScoper<DRAWBOT_SurfaceSuite1>& surfaceSuite,
                    AEFX_SuiteScoper<DRAWBOT_PathSuite1> pathSuite,
                    DRAWBOT_SupplierRef supplierRef,
                    DRAWBOT_SurfaceRef surfaceRef,
                    DRAWBOT_ColorRGBA color,
                    const Line& line);

    //events
    void CM_BackgroundButtonClicked();
    void CM_ForegroundButtonClicked();
    void CM_DeleteButtonClicked();

    PF_Err chrome::KeySelectParam::HandleLineClick(const float u, const float v, const bool shift, const bool alt, Line& line);

    //conversion methods
    std::pair<float, float> XYfromRGB(const float r, const float g, const float b);
    std::pair<float, float> UVfromRGB(const float r, const float g, const float b);
    std::pair<float, float> XYfromUV(float U, float V); //cpnverts without offset! 

    //conversion methods directly from view coodinates (mouse click, line drawing) to U, V  
    float XDrawFromU(const float u);
    float YDrawFromV(const float v);
    float UFromXDraw(const float xdraw);
    float VFromYDraw(const float ydraw);


    //help
    bool IsInTriangle(const std::pair<float, float>& p0, const std::pair<float, float>& p1, const std::pair<float, float>& p2, float x, float y, float& s, float& t);
    void InterpolateColor(float factor,
                          float r0, float g0, float b0,
                          float r1, float g1, float b1,
                          float r2, float g2, float b2,
                          float s, float t,
                          float &r, float &g, float &b);

    //help method for writing/flatting
    template<typename T>
    static PF_Err WriteValue(char*& dst, char* end, const T& value);

    //help method for reading/deflatting
    template<typename T>
    static PF_Err ReadValue(const char*& src, const char* end, T& value);


    //test methods
    void LogData(const std::string& subject, const ArbData* const data) const;

    //----------------------------------- members ------------------------------------------


    const unsigned int ChromaRes;

    HistogramCache Histogram;

    //both lines get the Data as well
    Line BackgroundLine;
    Line ForegroundLine;

    KeySelectArbData * Data = nullptr;

    TTAEPluginParamDiagramButton ButtonBackground;
    TTAEPluginParamDiagramButton ButtonForeground;
    TTAEPluginParamDiagramButton ButtonDelete;

    DRAWBOT_PointF32 Offset = { 0.0f, 0.0f };

    mutable std::mutex SaveMutex;

};


}