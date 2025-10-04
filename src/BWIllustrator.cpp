module;
#include <sstream>
#include <string>

import FlagIlustrator;
import UJImage;
export module BWIllustrator;

export class BWIllustrator : public FlagIlustrator
{
	public:
	BWIllustrator(); //defaul constructor
	BWIllustrator(int intRows, int intCols, PIXEL recPIXEL); //defeault constructor
	std::string generateImage();// redefinition
	~BWIllustrator();

};

std::string BWIllustrator::generateImage()
{
	std::stringstream ssPBM;
	ssPBM << "P1" << std::endl
	      << _Cols << ' ' << _Rows << std::endl;
		 // << 255 << std::endl;
		  
	//image body
    for(int r=0; r < _Rows; r++)
	{
        for(int c=0; c < _Cols; c++)
		{
            PIXEL recP = objImage -> getpixel(r,c);
			int ave = (recP.intRED + recP.intGREEN + recP.intBLUE)/3;
		ssPBM <<(ave < 128 ? "1" : "0") <<' ';
		}
        ssPBM << std::endl;		
	}	
    return ssPBM.str();	
}

BWIllustrator::BWIllustrator() : FlagIlustrator()
{
}

BWIllustrator::BWIllustrator(int intRows, int intCols, PIXEL recPIXEL)
 : FlagIlustrator(intRows,intCols,recPIXEL)
{
}

BWIllustrator::~BWIllustrator()
{
	//baseclass already handles deletion
}


