#include "Line.h"

//*****************************************************************************
//*                               LinePoint                                   *
//*                                                                           *
//*               class represents a point in a polygonal line                *
//*****************************************************************************
/*chrome::Point::Point(double x, double y, Point* prev, Point* next)
          :X(x), Y(y), Active(false)
{
  if (prev) prev->SetNext(this);
  if (next) next->SetPrev(this);
}

void chrome::Point::SetXY(double x, double y){
  X = x;
  Y = y;
}

void chrome::Point::SetPrev(Point* prev){
  Prev = prev;
  Prev->Next = this;
}

void chrome::Point::SetNext(Point* next){
  Next = next;
  Next->Prev = this;
}

void chrome::Point::SetActive(bool active){
  Active = active;
}*/

//*****************************************************************************
//*                                  Area                                     *
//*                                                                           *
//*                        class represents a rectangle                       *
//*****************************************************************************

chrome::Area::Area():left(0), right(0), top(0), bottom (0){};

//*****************************************************************************
//*                                  Line                                     *
//*                                                                           *
//*                             a polygonal line                              *
//*****************************************************************************

//*************************************
// LoadData
//
// sets the data. We store data outside
//*************************************
void chrome::Line::LoadData(PointData * const points, unsigned int * const numberOfPoints) {
  Points = points;
  NumberOfPoints = numberOfPoints;
  //set initial modus
  if (Modus == NONE) Modus = (NumberOfPoints && *NumberOfPoints > 0) ? INSERT : ADD;
}


//****************
// SetModus
//****************
void chrome::Line::SetModus(const LineModus modus) {
  Modus = modus;
}


//****************
// GetModus
//****************
chrome::LineModus chrome::Line::GetModus() const {
  return Modus; 
}

//*****************
// Clear
//*****************
void chrome::Line::Clear() {
  *NumberOfPoints = 0;
}

//****************
// DeleteAllPoints
//****************
void chrome::Line::DeleteAllPoints(){
  *NumberOfPoints = 0;
  CurrPoint = NO_CURRENT_POINT;
  Modus = ADD;
}

//**********
// GetPoints
//**********
const chrome::PointData * chrome::Line::GetPoints() const {
  return Points;
}

//*********
// Length
//*********
unsigned int chrome::Line::Length() const{
  return NumberOfPoints ? *NumberOfPoints : 0;
}

//*********
// GetStart
//*********
chrome::PointData* chrome::Line::GetStart() const {
  return (Points && Length() > 0) ? &Points[0] : nullptr;
}

//********
// GetEnde
//********
chrome::PointData* chrome::Line::GetEnde() const {
  return (Points && Length() > 0) ? &Points[Length() - 1] : nullptr;
}

//*********
// AddPoint
//*********
void chrome::Line::AddPoint(const float x, const float y){
  if (!Points || Length() == MAX_POINTS) return;

  PointData p;
  p.X = x;
  p.Y = y;
  p.Active = true;

  if (Length() > 0) {
    GetEnde()->Active = false;
  }

  Points[*NumberOfPoints].Active = true;
  Points[*NumberOfPoints].X = x;
  Points[*NumberOfPoints].Y = y;
  CurrPoint = static_cast<int>(*NumberOfPoints);
  (*NumberOfPoints)++;

  Modus = INSERT;
}

//*********
// InsPoint
//*********
void chrome::Line::InsPoint(const float x, const float y){
  if (!Points || Length() == 0) {
    AddPoint(x, y);
    return;
  }

  float mindistance;
  const int prevIdx = GetNearestSegment(x, y, mindistance);
  const int insertIdx = prevIdx + 1;

  memmove(Points + (insertIdx + 1), Points + insertIdx, (*NumberOfPoints - insertIdx) * sizeof(PointData));

  PointData p;
  p.X = x;
  p.Y = y;
  p.Active = true;

  Points[insertIdx] = p; 

  *NumberOfPoints = *NumberOfPoints + 1;
  CurrPoint = insertIdx;
  Modus = INSERT; //paranoia
}

//***********************
// DeactivateCurrentPoint
//***********************
void chrome::Line::DeactivateCurrentPoint(){
  if (IsCurrentPoint()) Points[CurrPoint].Active = false;
}


//**************
// ActivatePoint
//**************
void chrome::Line::ActivatePoint(const float x, const float y){
  if (!Points || Length() < 1) {
    CurrPoint = NO_CURRENT_POINT;
    return;
  }

  DeactivateCurrentPoint();
  
  unsigned int nearestIdx = 0;
  float dx = x - Points[0].X;
  float dy = y - Points[0].Y;
  float minDistance = std::sqrt(dx * dx + dy * dy);

  for (unsigned int i = 1; i < Length(); ++i) {
    dx = x - Points[i].X;
    dy = y - Points[i].Y;
    float distance = std::sqrt(dx * dx + dy * dy);
    if (distance < minDistance) {
      minDistance = distance;
      nearestIdx = i;
    }
  }

  CurrPoint = nearestIdx;
  Points[CurrPoint].Active = true;

}

//******************
// ActivateLastPoint
//******************
void chrome::Line::ActivateLastPoint() {
  if (!Points || Length() < 1) return;
  GetEnde()->Active = true;
}

//**********
// EditPoint
//**********
void chrome::Line::EditPoint(float x, float y){
  if (IsCurrentPoint()){
    PointData& point = (Points)[CurrPoint];
    point.X = x;
    point.Y = y;
  }
}

//*********
// DelPoint
//*********
void chrome::Line::DelPoint(){
  if (IsCurrentPoint()) {
    const unsigned int numPointsToMove = *NumberOfPoints - CurrPoint - 1;
    if (numPointsToMove > 0) {
      memmove(Points + CurrPoint, Points + CurrPoint + 1, numPointsToMove * sizeof(PointData));
    }
    *NumberOfPoints = *NumberOfPoints - 1;
    CurrPoint = NO_CURRENT_POINT;
  }
}


//********
// IsEmpty
//********
bool chrome::Line::IsEmpty() const{
  return !Points || !NumberOfPoints || *NumberOfPoints == 0;
}

//********************
// DistanceFromLine
//********************
float chrome::Line::DistanceFromLine(const float x, const float y) const {
  if (Surrounded(x, y)) return 0;
  float mindistance;
  GetNearestSegment(x, y, mindistance);
  return mindistance;
}

//********************
// GetNearestSegment
//********************
int chrome::Line::GetNearestSegment(const float x, const float y, float& mindistance) const {
  if (!Points || Length() < 2) {
    mindistance = std::numeric_limits<float>::infinity();
    return -1;
  }

  const size_t numberOfPoints = Length();
  int nearestIndex = 0;

  mindistance = DistanceFromSegment(0, x, y);
  for (size_t i = 1; i < numberOfPoints; ++i) {
    const float distance = DistanceFromSegment(i, x, y);
    if (fabs(distance) < fabs(mindistance)) {
      mindistance = distance;
      nearestIndex = static_cast<int>(i);
    }
  }
  mindistance = fabs(mindistance);
  return nearestIndex;
}

//********************
// DistanceFromSegment
//********************
float chrome::Line::DistanceFromSegment(const size_t startIndex, const float x, const float y) const {
  
  if (!Points || Length() < 1) {
    return std::numeric_limits<float>::infinity();
  }

  if (Length() == 1) {
    const PointData& P = Points[0];
    const float dx = x - P.X;
    const float dy = y - P.Y;
    return std::sqrt(dx * dx + dy * dy);
  }

  const size_t indexa = startIndex % Length();
  const size_t indexb = (startIndex + 1) % Length();

  const PointData& A = Points[indexa];
  const PointData& B = Points[indexb];

  const float ax = B.X - A.X;   //Vektor AB
  const float ay = B.Y - A.Y;
  const float denom = std::sqrt(ax * ax + ay * ay);

  if (denom == 0.0) {
    const float dx = x - A.X;
    const float dy = y - A.Y;
    return std::sqrt(dx * dx + dy * dy);
  }

  const float bx = x - A.X; //Vektor AP
  const float by = y - A.Y;
  const float cx = x - B.X; //Vektor BP
  const float cy = y - B.Y;

  if ((ax * bx + ay * by) <= 0.0f) {
    return std::sqrt(bx * bx + by * by);
  }
  if ((ax * cx + ay * cy) >= 0.0f) {
    return std::sqrt(cx * cx + cy * cy);
  }

  return std::abs(ax * by - ay * bx) / denom;
}

//*****************************************************
// Surrounded
//
// Checks if point inside or outside
// in and out are interchanged when surroundes == false
//*****************************************************
bool chrome::Line::Surrounded(float x, float y) const {

  if (!Points || Length() < 1) return false;

  // Winding number test: count signed edge crossings of a horizontal ray.
  // Uses only multiplications and comparisons — no sqrt or acos.
  int winding = 0;
  const size_t n = Length();

  for (size_t i = 0; i < n; ++i) {
    const PointData& A = Points[i];
    const PointData& B = Points[(i + 1) % n];

    if (A.Y <= y) {
      if (B.Y > y) {
        // Upward crossing: point must be left of edge AB
        if ((B.X - A.X) * (y - A.Y) - (x - A.X) * (B.Y - A.Y) > 0.0f)
          ++winding;
      }
    }
    else {
      if (B.Y <= y) {
        // Downward crossing: point must be right of edge AB
        if ((B.X - A.X) * (y - A.Y) - (x - A.X) * (B.Y - A.Y) < 0.0f)
          --winding;
      }
    }
  }
  return winding != 0;
}

//************************************************
// GetNearestPointOnLine
//
// Berechnet den Punkt(xn,yn) auf der Linie
// der dem gegebenen Punkt(x,y) am naechsten liegt
//************************************************
void chrome::Line::GetNearestPointOnLine(const float x, const float y, float &xn, float &yn) const {
  xn = yn = 0.0f;

  if (!Points || Length() < 2) return; 

  float dummyDist;
  int nearestIndex = GetNearestSegment(x, y, dummyDist);
  if (nearestIndex < 0) return;

  const size_t numberOfPoints = Length();
  const PointData& A = Points[nearestIndex];
  const PointData& B = Points[(nearestIndex + 1) % numberOfPoints];

  const float ax = B.X - A.X;     // Vektor AB
  const float ay = B.Y - A.Y;
  const float bx = x - A.X;       // Vektor AP
  const float by = y - A.Y;
  const float cx = x - B.X;       // Vektor BP
  const float cy = y - B.Y;

  if ((ax * bx + ay * by) <= 0) { //Test ob ausserhalb Seite A
    xn = A.X;
    yn = A.Y;
  }
  else if ((ax * cx + ay * cy) >= 0) { //Test ob ausserhalb Seite B
    xn = B.X;
    yn = B.Y;
  }
  else { //falls nicht, berechnen
    float t = (bx * ax + by * ay) / (ax * ax + ay * ay);
    xn = A.X + t * ax;
    yn = A.Y + t * ay;
  }
}


bool chrome::Line::IsCurrentPoint() const {
  return Length() > 0 && CurrPoint < Length();
}