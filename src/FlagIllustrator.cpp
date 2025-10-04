module;

#include <iostream>
#include <cstdlib>
#include <cmath>
#include <string>
#include <sstream>

import UJImage;


export module FlagIlustrator;

export enum FLAGTYPE
{
   NIGERIA = 1,
   JAPAN = 2,
   AUSTRIA = 3
   
};


export class FlagIlustrator
{
	public:
	void illustrateFlag(FLAGTYPE Flag);

	protected:
	//no arg constructor
	FlagIlustrator();
	//constructor with arguments
	FlagIlustrator(int intRows, int intCols, PIXEL recPIXEL);
	//destructor
	~FlagIlustrator();
	//core functionality
	//std::string toPPM();
	//function to ilustrate the flags
	//void illustrateFlag(FLAGTYPE Flag);
	//member function
	std::string generateImage();
	
	//protected:
	UJImage* objImage;
	int _Rows;
	int _Cols;
	
	
	//constants
	static constexpr int _radius = 100;
	static constexpr PIXEL RED = {255,0,0};
	static constexpr PIXEL GREEN = {0,255,0};
	static constexpr PIXEL BLUE = {0,0,255};
	
	
	
	private:
	//utility functions
	//void validateflag(FLAGTYPE flag); //function to validate the flag type
	double distbtwnTwoPnts(int X2,int Y2,int ROWS, int COLS); //function to calculate the distance between the center and the points of interest
	void mkJPflag(int rows,int cols); //function to draw a japan flags
	void mkNijaflag(int rows, int cols); //function to draw nigerian flag
	void mkAustflag(int rows, int cols); //function to draw australian flag
};

//class definition

double FlagIlustrator::distbtwnTwoPnts(int X2,int Y2,int ROWS,int COLS)
{
	int CX1 = COLS/2;
	int CY1 = ROWS/2;
	return sqrt(pow(X2 - CX1,2) + pow(Y2 - CY1,2));
}

FlagIlustrator::~FlagIlustrator()
{
	delete[] objImage; //life cycle management, deletion of the object image
}

FlagIlustrator::FlagIlustrator()
{
	objImage = new UJImage();
}

void FlagIlustrator::mkJPflag(int rows,int cols)
{
	for(int r =0; r < rows;r++)
		{
			for(int c =0; c < cols; c++)
				{
					if(distbtwnTwoPnts(c,r,rows,cols) < _radius)
					{
						objImage -> setPixel(r,c,RED); //delegation using another object to make the work of changing the color of the pixels
					}
				}
		}
}

void FlagIlustrator::mkNijaflag(int rows, int cols)
{
	for(int r=0; r < rows; r++)
	{
		for(int c=0; c < cols/3; c++)
		{
			objImage -> setPixel(r,c,GREEN); //delegation
		}
	}
	
	for(int r=0; r < rows; r++)
	{
		for(int c = (cols - cols/3); c < cols; c++)
		{
			objImage -> setPixel(r,c,GREEN); //delegation
		}
	}
}

void FlagIlustrator::mkAustflag(int rows, int cols)
{
	for(int r =0; r < rows/3; r++)
	{
		for(int c=0; c < cols; c++)
		{
			objImage -> setPixel(r,c,RED); //delegation
		}
	}
	
	for(int r = (rows - rows/3); r < rows; r++)
	{
		for(int c = 0; c < cols; c++)
		{
			objImage -> setPixel(r,c,RED); //delegation
		}
	}
}


FlagIlustrator::FlagIlustrator(int intRows, int intCols, PIXEL recPIXEL)
{
	objImage = new UJImage(intRows,intCols,recPIXEL); //life cycle management
	_Rows = intRows;
	_Cols = intCols;
	
}

void FlagIlustrator::illustrateFlag(FLAGTYPE Flag)
{
	switch(Flag){
		case NIGERIA :
		{
		    mkNijaflag(_Rows,_Cols);
            break;			
		}
		case JAPAN:
		{
		    mkJPflag(_Rows,_Cols);
			break;
		}
		case AUSTRIA:
		{
			mkAustflag(_Rows,_Cols);
			break;
		}
		default:
		{
			std::cerr << " the type of flag wanted can't be ilustrated" << std::endl;
			exit(ERR_FLAG);
		}
	}
}

std::string FlagIlustrator::generateImage()
{
	//function to be redefined by base classes
	return "";
}




