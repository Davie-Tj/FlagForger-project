module;

#include <sstream>
#include <string>

import UJImage;
import FlagIlustrator;

export module GrayscaleIllustrator;

export class GrayscaleIllustrator : public FlagIlustrator
{
	public:
	//default constructor
	GrayscaleIllustrator();
	//constructor with parameters
	GrayscaleIllustrator(int intRows, int intCols, PIXEL recPIXEL);
	//core functionality
	std::string generateImage(); //redefinition of the function in the base classS
    ~GrayscaleIllustrator();
};

GrayscaleIllustrator::GrayscaleIllustrator() : 	FlagIlustrator() //constructor chaining
{
}

GrayscaleIllustrator::GrayscaleIllustrator(int intRows, int intCols, PIXEL recPIXEL)
: 	FlagIlustrator(intRows,intCols,recPIXEL)
{
}

std::string GrayscaleIllustrator::generateImage()
{
	//image header
	std::stringstream ssPGM;
	ssPGM << "P2" <<std::endl
	      << _Cols << ' ' << _Rows << std::endl
		  << 255 << std::endl;
	//image body
	for(int r =0; r < _Rows; r++)
	{
		for(int c =0; c < _Cols; c++)
		{
			//get pixel colour
			PIXEL recP = objImage -> getpixel(r,c);
			
			//calculate grayscale
			int intGray = (recP.intRED + recP.intGREEN + recP.intBLUE)/3;
			//enforce range
			if(intGray < 0) 
				intGray = 0;
			if(intGray > 255)
				intGray = 255;
			ssPGM << intGray << " ";
		}
	}
	return ssPGM.str();
}

GrayscaleIllustrator::~GrayscaleIllustrator()
{
}

