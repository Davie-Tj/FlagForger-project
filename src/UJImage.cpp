module;

#include <iostream>
#include <cstdlib>
#include <string>
#include <sstream>

export module UJImage;

//exit codes
export enum EXIT_CODES
{
    ERR_BOUNDS = -2,
	ERR_FLAG,
	SUCCESS
};

//structure of one pixel 
export struct PIXEL
{
	int intRED;
	int intGREEN;
	int intBLUE;
};

//aliases
using IMAGEROW = PIXEL*;
using IMAGE = IMAGEROW*;

export class UJImage
{	
    public:
	//default constructor
	UJImage();
	//constructor with parameters
	UJImage(int intRows, int intCols, PIXEL recPIXEL);
	//copy cinstructor
	UJImage(const UJImage& objImage);
	//destructor
	~UJImage();
	//accessor to get pixel
	PIXEL getpixel(int x,int y) const;
	//core functionality
	std::string toPPM() const;
	
	//getterrs/accessors
	int getRows() const;
	int getCols() const;
	
	//mutaters / setters
	void setPixel(int Row,int Col,PIXEL color);
	
	//bounds
	static constexpr int MIN_SIZE = 0;
	static constexpr int MAX_SIZE = 10000;
	static constexpr int MIN_COLOR = 0;
	static constexpr int MAX_COLOR = 255;
	
	//default values
	static constexpr int DEFAUL_ROWS = 400;
	static constexpr int DEFAULT_COLS = 400;
	static constexpr PIXEL DEFAULT_PIXEL = {255,255,255};
     
    private:
	//utility functions
	void allocmem(int ROWS, int COLS, PIXEL recPixel); //allocate memory and set the pixels to white colour
	void enforcebounds(int ROWS, int COLS); //validate the width and height that are within correct bounds
	void pixelbounds(int color); // validate the bounds of the pixels, must be within the range [0,255]
	void deallocmem(); //function to dalocate memoryS
	void clone(const UJImage& objImage); //function to clone the pixels
	//state variables
    int _Rows;
	int _Cols;
	IMAGE _UJImage;
	
};

//class definition
void UJImage::enforcebounds(int ROWS, int COLS)
{
	if(ROWS < MIN_SIZE || ROWS > MAX_SIZE
	|| COLS < MIN_SIZE || COLS > MAX_SIZE)
	{
		std::cerr << "Error, either width or hight of the image is out of bounds" << std::endl;
		exit(ERR_BOUNDS);
	}
}

void UJImage::pixelbounds(int color)
{
	if(color < MIN_COLOR || color > MAX_COLOR)
	{
		std::cerr << "colour out of bound" <<std::endl;
		exit(ERR_BOUNDS);
	}
}


void UJImage::allocmem(int ROWS, int COLS, PIXEL recPixel)
{
	_Rows = ROWS;
	_Cols = COLS;
	_UJImage = new IMAGEROW[_Rows];
	for(int r =0; r < _Rows; r++)
	{
		_UJImage[r] = new PIXEL[_Cols];
		for(int c =0; c < _Cols; c++)
		{
			_UJImage[r][c] = recPixel;
		}
	}
}
UJImage::UJImage() : UJImage(DEFAUL_ROWS,DEFAULT_COLS,DEFAULT_PIXEL) //constructor chaining
{
}

UJImage::UJImage(int intRows, int intCols, PIXEL recPIXEL)
{
	pixelbounds(recPIXEL.intRED);
	pixelbounds(recPIXEL.intGREEN);
	pixelbounds(recPIXEL.intBLUE);
	enforcebounds(intRows,intCols);
	allocmem(intRows,intCols,recPIXEL);
}

void UJImage::clone(const UJImage& objImage)
{
	for(int r=0; r < objImage._Rows;r++)
	{
		for(int c=0; c < objImage._Cols; c++)
		{
			_UJImage[r][c] = objImage._UJImage[r][c];
		}
	}
}



UJImage::UJImage(const UJImage& objImage)
{
	//allocate memory
	allocmem(objImage._Rows,objImage._Cols,DEFAULT_PIXEL);
	//clone pixels
	clone(objImage);
}


void UJImage::setPixel(int Row,int Col,PIXEL color)
{
	_UJImage[Row][Col] = color;
}


int UJImage::getRows() const
{
	return _Rows;
}

int UJImage::getCols() const
{
	return _Cols;
}

void UJImage::deallocmem()
{
	for(int r =0; r < _Rows; r++)
	{
		delete[] _UJImage[r];
	}
	delete[] _UJImage;
}


UJImage::~UJImage()
{
	deallocmem();
}

std::string UJImage::toPPM() const
{
	std::stringstream ssPPM;
	ssPPM << "P3" << std::endl
	      << _Cols << ' ' << _Rows << std::endl
		  << 255 << std::endl;
	//image body
    for(int r=0; r < _Rows; r++)
	{
		for(int c=0; c < _Cols; c++)
		{
		    ssPPM << _UJImage[r][c].intRED << ' '
			      << _UJImage[r][c].intGREEN << ' '
				  << _UJImage[r][c].intBLUE << ' ';
		}
		ssPPM << std::endl;
	}
  return ssPPM.str();
}

PIXEL UJImage::getpixel(int x,int y) const
{
	if( x < 0 || x > _Rows
	|| y < 0 || y > _Cols)
	{
		return DEFAULT_PIXEL;
	}
	return _UJImage[x][y];
}
