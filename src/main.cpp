#include <iostream>

import UJImage;
import FlagIlustrator;
import BWIllustrator;
import GrayscaleIllustrator;

using namespace std;

int main(){
	//FlagIlustrator objflagilustrator(600, 600, {255,255,255});
	//elustrate the flag of choice
	//objflagilustrator.illustrateFlag(AUSTRIA);
	//cout << objflagilustrator.toPPM();
	GrayscaleIllustrator objGrayIL(600,800,{255,255,255});
	objGrayIL.illustrateFlag(JAPAN);
	cout << objGrayIL.generateImage();
	//BWIllustrator objIllustrator(600,600,{255,255,255});
	//objIllustrator.illustrateFlag(NIGERIA);
	//cout << objIllustrator.generateImage();

	return SUCCESS;
}