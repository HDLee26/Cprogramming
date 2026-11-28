// 직사각형만을 전제로 함
#include <stdio.h>

# define POINT_COUNT 4

// 2차원 평면 위의 점
typedef struct Point2D
{
	double x, y;
} Point2D;

// 사각형 구조체 정의
typedef struct Rect
{
	Point2D pointsRect[POINT_COUNT];
	double width, height, area;
	
	void (*setDimensions)(struct Rect*, const Point2D*);
	double (*getWidth)(const struct Rect*);
	double (*getHeight)(const struct Rect*);
	double (*getArea)(const struct Rect*);
	void (*showDimensions)(const struct Rect*);
} Rect;

void constructRect(Rect* rect);
int inputRectPoints(Rect* rect);
void setDimensions(Rect* rect, const Point2D dots[POINT_COUNT]);
void getDimensions(Rect* rect);
double getWidth(const Rect* rect);
double getHeight(const Rect* rect);
double getArea(const Rect* rect);
void showDimensions(const Rect* rect);

int main(void)
{
	// Create a Recatnagle object
	Rect rect; 
	// 생성자
	constructRect(&rect);

	if (!(inputRectPoints(&rect)))
		return 1;

	rect.showDimensions(&rect);

	return 0;
}

// Rect 객체에 대한 생성자
void constructRect(Rect* rect)
{
	for (size_t i = 0; i < POINT_COUNT; i++)
	{
		rect->pointsRect[i].x = 0;
		rect->pointsRect[i].y = 0;
	}
	rect->width = 0;
	rect->height = 0;
	rect->area = 0;
	// 각 함수의 주소를 멤버 변수에 저장함
	rect->setDimensions = setDimensions;
	rect->getWidth = getWidth;
	rect->getHeight= getHeight;
	rect->getArea = getArea;
	rect->showDimensions = showDimensions;
}

// 사용자로부터 4개 점의 좌표를 입력 받는 함수
int inputRectPoints(Rect* rect)
{
	Point2D dots[POINT_COUNT] = { { 0, 0 } };
	
	for (size_t i = 0; i < POINT_COUNT; i++)
	{
		printf("%zu번째 점의 좌표를 입력하세요(예시 4, 5): ", i + 1);
		if (scanf_s("%lf, %lf", &dots[i].x, &dots[i].y) != 2)
		{
			puts("잘못된 입력입니다.");
			return 0;
		}
	}

	rect->setDimensions(rect, dots);
	return 1;
}

// 입력 받은 점 4개를 사각형 객체에 저장하고 폭과 높이 갱신
void setDimensions(Rect* rect, const Point2D dots[POINT_COUNT])
{
	for (size_t i = 0; i < POINT_COUNT; i++)
		rect->pointsRect[i] = dots[i];
	getDimensions(rect);
}

void getDimensions(Rect* rect)
{
	rect->width = rect->getWidth(rect);
	rect->height = rect->getHeight(rect);
	rect->area = rect->getArea(rect);
}

double getWidth(const Rect* rect)
{
	double minX = rect->pointsRect[0].x;
	double maxX = rect->pointsRect[0].x;

	for (size_t i = 0; i < POINT_COUNT; i++)
	{
		double x = rect->pointsRect[i].x;

		if (x < minX) minX = x;
		if (x > maxX) maxX = x;
	}
	return maxX - minX;
}

double getHeight(const Rect* rect)
{
	double minY = rect->pointsRect[0].y;
	double maxY = rect->pointsRect[0].y;

	for (size_t i = 0; i < POINT_COUNT; i++)
	{
		double y = rect->pointsRect[i].y;

		if (y < minY) minY = y;
		if (y > maxY) maxY = y;
	}
	return maxY - minY;
}
// Function to find the area
double getArea(const Rect* rect)
{
	return (rect->width) * (rect->height);
}

// Function to print the dimensions
void showDimensions(const Rect* rect)
{
	for (size_t i = 0; i < POINT_COUNT; i++)
		printf("점%zu: (%.2f, %.2f) \n", i + 1, rect->pointsRect[i].x, rect->pointsRect[i].y);
	
	printf("폭: %.2f, 높이: %.2f \n", rect->width, rect->height);
	printf("넓이: %.2f \n", rect->area);
}
