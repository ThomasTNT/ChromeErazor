#pragma once

#include <vector>
#include <limits>
#include <cmath>
#include <algorithm>
#include <cstddef>
      
namespace chrome {
  
//*****************************************************************************
//*                               Datatypes                                   *
//*                                                                           *
//*               class represents a point in a polygonal line                *
//*****************************************************************************

struct PointData {
  float X = 0.0;
  float Y = 0.0;
  bool   Active = false;
};



//*****************************************************************************
//*                                  Area                                     *
//*                                                                           *
//*                        class represents a rectangle                       *
//*****************************************************************************
class Area {
  public:
    Area();
    float left;
    float right;
    float top;
    float bottom;
};


//*****************************************************************************
//*                                  Line                                     *
//*                                                                           *
//*                             a polygonal line                              *
//*****************************************************************************
const unsigned int NO_CURRENT_POINT = UINT_MAX;
static constexpr uint32_t MAX_POINTS = 100;

enum LineModus {
  NONE,    // at start
  ADD,     // every click adds a point. Ends when another mode was choosen. Starts at empty line. 
  SELECT,  // every click selects a point, goes to status move (when pressed shift when clicked)
  MOVE,    // a click sets the point (after click in state SELECT and selected point, goes back to INSERT)
  INSERT   // instead of add used when a line is not empty 
};

class Line{
  public:

    //sets the data. We store data outside
    void LoadData(PointData * const points, unsigned int * const numberOfPoints);

    void Clear();

    unsigned int Length() const;

    PointData* GetStart() const;
    PointData* GetEnde() const;

    void ActivatePoint(float x, float y);
    void ActivateLastPoint();
    void DeactivateCurrentPoint();

    void AddPoint(const float x, const float y);
    void InsPoint(const float x, const float y);
    void EditPoint(const float x, const float y);
    void DelPoint();
    void DeleteAllPoints(); 

    const PointData * GetPoints() const;

    bool IsEmpty() const;
    
    float DistanceFromLine(const float x, const float y) const;

    bool Surrounded(float x, float y) const;
    void GetNearestPointOnLine(const float x, const float y, float &xn, float &yn) const;
    
    void SetModus(const LineModus modus);
    LineModus GetModus() const;

  private:

    
    int GetNearestSegment(const float x, const float y, float& mindistance) const;

    float DistanceFromSegment(const size_t startIndex, const float x, const float y) const;

    bool IsCurrentPoint() const; 

    unsigned int CurrPoint = NO_CURRENT_POINT;
    PointData * Points = nullptr; 
    unsigned int * NumberOfPoints = nullptr;

    LineModus Modus = NONE;
};


} //endof namespace

