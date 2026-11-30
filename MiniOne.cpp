#include <iostream>
#include<fstream>
#include<string>
#include<vector>
#include<cmath>

using namespace std;

struct ImageV {
    vector < vector<int>> ImageData;
    int Columns, Rows, MaxGray;
    string ImageFile;
    string Comment;
    bool ImageLoaded;
    bool ImageModified;

    int loadImage(string ImageName) {
        // Try to open the file for reading data
        ifstream FCIN(ImageName);
        if (!FCIN.is_open())
            return -1;

        string MagicNumber;
        // Read Magic Number and check format
        getline(FCIN, MagicNumber);
        if (MagicNumber != "P2") {
            FCIN.close();
            return -2;
        }

        // Read and Save Existing Optional Comment
        if (FCIN.peek() == '#')
            getline(FCIN, Comment);

        //Read cols, rows and max maxGray _Create_lock_level_ information
        FCIN >> Columns >> Rows >> MaxGray;

        // Create a dynamic 2D array using vector
        ImageData = vector<vector<int>>(Rows, vector<int>(Columns));

        for (int r = 0; r < Rows; r++)
            for (int c = 0; c < Columns; c++)
                FCIN >> ImageData[r][c];
        // Check if entire image has been loaded
        if (FCIN.fail())
            return -3;

        FCIN.close();
        ImageFile = ImageName;
        ImageLoaded = true;
        ImageModified = false;
        return 0;
    }

    int saveImage(string FileName) {
        if (!ImageLoaded)
            return -2;
        // Open File
        ofstream FCOUT(FileName);

        if (!FCOUT.is_open())
            return -1;
        // Write Magic number, Comment, Cols, Rows and Max Gray level in the PGM file
        FCOUT << "P2\n# Image created by a C++ program\n"
            << Columns << " " << Rows << endl << MaxGray << endl;
        //Write Data in Files
        for (int r = 0; r < Rows; r++) {
            for (int c = 0; c < Columns; c++)
                FCOUT << ImageData[r][c] << " ";
            FCOUT << endl;
        }
        //Close File
        FCOUT.close();
        ImageModified = false;
        return 0;
    }

    int saveImage() {
        //Default Save Image: Overwrite the Source File
        return saveImage(ImageFile);
    }

    // A Useful function to check if the given row and coluns are within range

    bool InRange(int r, int c) {
        if (0 <= r && r < Rows && 0 < c && c < Columns)
            return true;
        return false;
    }

    void Negative() {
        for(int i=0;i<Rows;i++)
        {
            for(int j=0;j<Columns;j++)
            {
                ImageData[i][j]=MaxGray-ImageData[i][j];
            }
        }
        return;
    }

    void ChangeB(double Mul = 1, int Add = 0) {
        // Change brightness intensity using a multiplicative and additive Factor
        // so new value is Mul * Old Value  + Add
        for(int i=0;i<Rows;i++)
        {
            for(int j=0;j<Columns;j++)
            {
                double value;
                value=Mul*ImageData[i][j]+Add;
                if(value>MaxGray)
                {
                    value=MaxGray;
                }
                else if(value<0)
                {
                    value=0;
                }
                ImageData[i][j]=(int)value;
            }
        }
    }

    void RotateFull(double theta) {
        // Rotate the entire image using inverse mapping 
        // Make sure the entire image remains within the view after rotation
        theta = -3.1415 / 180 * theta;
        double ct = cos(theta);
        double st = sin(theta);
        int newcols = Columns*fabs(ct) + Rows*fabs(st);
        int newrows = Columns*fabs(st) + Rows*fabs(ct);

        vector<vector<int>> I = vector<vector<int>>(newrows,vector<int>(newcols));

        double cr = (Rows - 1) / 2.0, cc = (Columns - 1) / 2.0;
        double ncr = (newrows - 1) / 2.0, ncc = (newcols - 1) / 2.0;

        for(int r=0; r<newrows; r++)
        {
            for(int c=0; c<newcols; c++)
            {
                double dr = r - ncr;
                double dc = c - ncc;

                int nr = dr * ct - dc * st + cr;
                int nc = dr * st + dc * ct + cc;

                if(InRange(nr,nc))
                {
                    I[r][c] = ImageData[nr][nc];
                }
            }
        }
        ImageData = I;
        Rows = newrows;
        Columns = newcols;
    }

    void RotateClip(double theta) {
        // Rotate the entire image using inverse mapping 
        // Clip the image if not in range

        theta = -3.1415 / 180 * theta;
        double ct = cos(theta);
        double st = sin(theta);

        vector<vector<int>> I = vector<vector<int>>(Rows + 1, vector<int>(Columns + 1));
        double cr = (Rows - 1) / 2.0, cc = (Columns - 1) / 2.0;

        for (int r = 0; r < Rows; r++) 
        {
            for (int c = 0; c < Columns; c++) 
            {
                double dr = r - cr;
                double dc = c - cc;
                int nr = dr * ct - dc * st + cr;
                int nc = dr * st + dc * ct + cc;
                if (InRange(nr, nc))
                    I[r][c] = ImageData[nr][nc];
            }
        }
        ImageData = I;
        return;
    }

    void StretchContrast() {
        // In linear contrast streatching the new intensity value is computed using fornula
        // MaxGray * (OldValue - MinVlaue)/(MaxValue - MinValue)
        //MinValue/MaxValue if overall minimum/maximum value in the entire image
        int MaxVal=ImageData[0][0];
        int MinVal=ImageData[0][0];
        //finding maximum and minimium values in image
        for(int i=0;i<Rows;i++)
        {
            for(int j=0;j<Columns;j++)
            {
                if(ImageData[i][j]>MaxVal)
                {
                    MaxVal=ImageData[i][j];
                }
                else if (ImageData[i][j]<MinVal)
                {
                    MinVal=ImageData[i][j];
                }
            }
        }
        if (MaxVal!=MinVal)
        {
            for(int i=0;i<Rows;i++)
            {
                for(int j=0;j<Columns;j++)
                {
                    ImageData[i][j] =  MaxGray * (ImageData[i][j] - MinVal)/(MaxVal - MinVal);
                }
            }
        }
        return;
    }

    void VFlip() {
        // Filp the image so that new image is reflection in the y-axis (columns) direction
        for(int i=0;i<Rows;i++)
        {
            for(int j=0;j<Columns/2;j++)
            {
                int temp;
                temp=ImageData[i][j];
                ImageData[i][j]=ImageData[i][Columns-j-1];
                ImageData[i][Columns-j-1]=temp;
            }
        }
    }
    
	void HFlip() {
        // Filp the image so that new image is reflection in the x-axis (rows) direction
        for(int i=0;i<Rows/2;i++)
        {
            for(int j=0;j<Columns;j++)
            {
                int temp;
                temp=ImageData[i][j];
                ImageData[i][j]=ImageData[Rows-i-1][j];
                ImageData[Rows-i-1][j]=temp;
            }
        }
    }

    void Crop(int Left, int Top, int Right, int bottom) {
        // modify the image data so that it is croped part of the image
        if (Left < 0 || Top < 0 || Right >= Columns || bottom >= Rows)
        {
            return;
        }
        if (Left > Right || Top > bottom)
        {
            return;
        }
        int NewColumns = Right - Left + 1;
        int NewRows = bottom - Top + 1;

        vector<vector<int>> I(NewRows, vector<int>(NewColumns));

        for (int i = 0; i < NewRows; i++)
        {
            for (int j = 0; j < NewColumns; j++)
            {
                I[i][j] = ImageData[Top + i][Left + j];
            }
        }
        ImageData = I;
        Rows = NewRows;
        Columns = NewColumns;
    }

    void Scale(double Ratio) {
        // Calculate new rows and columns and call the resize function
        int NewRows=int(Rows*Ratio);
        int NewColumns=int (Columns*Ratio);
        if(NewRows<1 || NewColumns<1)
        {
            return;
        }
        Resize(NewRows,NewColumns);
    }

    void Resize(int NR, int NC) {
        // Resize the image so that it has given number of rows (NR) and columns(NC)   
        // Using the reverse mapping from the target image to source

        double RRatio = Rows / (double)NR, CRatio = Columns / (double)NC;

        vector<vector<int>> I = vector<vector<int>>(NR, vector<int>(NC));

        for (int r = 0; r < NR; r++)
            for (int c = 0; c < NC; c++) {
                int R = r * RRatio, C = c * CRatio;
                if (InRange(R, C))
                    I[r][c] = ImageData[R][C];
            }

        ImageData = I;
        Rows = NR;
        Columns = NC;
        return;
    }

    void Threshold(int T) {
        // Apply a threshold so that intensity value greater than threshold 
        // is set to MaxGray and intensity less than or equal to threshold becoms 0
        // i.e. Image becomes binary (Two intensity levels only)
        for(int i=0;i<Rows;i++)
        {
            for(int j=0;j<Columns;j++)
            {
                if(ImageData[i][j]>T)
                {
                    ImageData[i][j]=MaxGray;
                }
                else if(ImageData[i][j]<=T)
                {
                    ImageData[i][j]=0;
                }
            }
        }
    }

    void IntensityClip(int LowRange, int HighRange) {
        // For the entire image the intensity greate than HighRange is set to HighRange
        //and the intensity less than lowRange is set to LowRange
        if(LowRange>HighRange)
            return;
        for(int i=0;i<Rows;i++)
        {
            for(int j=0;j<Columns;j++)
            {
               if (ImageData[i][j]>HighRange)
               {
                    ImageData[i][j]=HighRange;
               }
               else if(ImageData[i][j]<LowRange)
               {
                    ImageData[i][j]=LowRange;
               }    
            }
        }
    }

    //sorting in ascending order. required for medianfilter function
    void sortArray(vector<int>& window, int n)
    {
        int count = 0;
        for(int i=0; i<n-1; i++)
        {
            for(int j=i+1; j<n; j++)
            {
                if(window[i]>window[j])
                {
                    int temp=window[i];
                    window[i] = window[j];
                    window[j] = temp;
                }
                count++;
            }
        }
    }

    void MedianFilter(int NeighborhoodSize) {
        //Every intensity value is replaced with the median
        //value of intensities within a neighborhood of spesified size
        //temporary array
        vector<vector<int>> I = vector<vector<int>>(Rows, vector<int>(Columns));
        I = ImageData;
        //vector for sorting
        int size = NeighborhoodSize*NeighborhoodSize;
        vector<int> window = vector<int>(size);


        //covering all rows and columns
        for(int r=0; r<Rows; r++)
        {
            for(int c=0; c<Columns; c++)
            {
                //checking if ther is a block
                if((r > NeighborhoodSize/2 - 1 && r < Rows-NeighborhoodSize/2) && (c > NeighborhoodSize/2 - 1 && c < Columns-NeighborhoodSize/2))
                {
                    int k=0;
                    //initializing 1d vector with the block
                    for(int i=r-NeighborhoodSize/2; i<=r+NeighborhoodSize/2; i++)
                    {
                        for(int j=c-NeighborhoodSize/2; j<=c+NeighborhoodSize/2; j++)
                        {
                            window[k] = I[i][j];
                            k++;
                        }
                    }
                    //sorting the 1d vector
                    sortArray(window,size);
                    ImageData[r][c] = window[size/2];
                }
            }
        }
    }

    void MaxFilter(int NeighborhoodSize) {
        //copying original vector to temporary vector I
        vector<vector<int>> I = vector<vector<int>>(Rows , vector<int>(Columns));
        I = ImageData;
        //covering all rows and columns
        for(int r=0; r<Rows; r++)
        {
            for(int c=0; c<Columns; c++)
            {
                //determining max
                int max = I[r][c];
                if((r > NeighborhoodSize/2 - 1 && r < Rows-NeighborhoodSize/2) && (c > NeighborhoodSize/2 - 1 && c < Columns-NeighborhoodSize/2))
                {
                    //finding highest number in the array
                    for(int i=r-NeighborhoodSize/2; i<=r+NeighborhoodSize/2; i++)
                    {
                        for(int j=c-NeighborhoodSize/2; j<=c+NeighborhoodSize/2; j++)
                        {
                            if(I[i][j] > max)
                            {
                                max = I[i][j];
                            }
                        }
                    }
                    //putting maximum in the original iamge
                    ImageData[r][c] = max;
                }
            }
        }
    }

    void MinFilter(int NeighborhoodSize) {
        //copying original vector to temporary vector I
        vector<vector<int>> I = vector<vector<int>>(Rows , vector<int>(Columns));
        I = ImageData;
        //covering all rows and columns
        for(int r=0; r<Rows; r++)
        {
            for(int c=0; c<Columns; c++)
            {
                //determining max
                int min = I[r][c];
                if((r > NeighborhoodSize/2 - 1 && r < Rows-NeighborhoodSize/2) && (c > NeighborhoodSize/2 - 1 && c < Columns-NeighborhoodSize/2))
                {
                    //finding highest number in the array
                    for(int i=r-NeighborhoodSize/2; i<=r+NeighborhoodSize/2; i++)
                    {
                        for(int j=c-NeighborhoodSize/2; j<=c+NeighborhoodSize/2; j++)
                        {
                            if(I[i][j] < min)
                            {
                                min = I[i][j];
                            }
                        }
                    }
                    //putting maximum in the original iamge
                    ImageData[r][c] = min;
                }
            }
        }
    }
    

    int ApplyFilter(vector<vector<double>> FilterMask, int i, int j) {
        // Apply the given special filter on this image at row i column j
		double S = 0;
        int a = FilterMask.size();
        int b= FilterMask[0].size();
        //finding offsets
        int offr = a/2;
        int offc = b/2;
        for(int m=0; m < a; m++)
        {
            for(int n=0; n < b; n++)
            {
                int r = m + i - offr;
                int c = n + j - offc;
                if(InRange(r,c))
                {
                    S += FilterMask[m][n]*ImageData[r][c];
                }
            }
        }
        if(S<0) 
            S=0;
        else if(S>MaxGray)
            S=255;
		
        return (int)S;
    }


    void SpatialFilter(vector<vector<double>> FilterMask) {
        // Apply the given special filter on this image
        vector<vector<int>> I = vector<vector<int>>(Rows, vector<int>(Columns));
        I = ImageData;
        for(int r=0; r<Rows; r++)
        {
            for(int c=0; c<Columns; c++)
            {
                I[r][c] = ApplyFilter(FilterMask,r,c);
            }
        }
        ImageData = I;
    }

    void H_Cat(ImageV& Second) {
        // Concatenate the second Image to the left of this image
        int newcols = Columns + Second.Columns;
        vector<vector<int>> I = vector<vector<int>>(Rows, vector<int>(newcols));
        if(Second.Rows != Rows)
        {
            Second.Resize(Rows,Second.Columns);
        }
        for(int r=0; r<Rows; r++)
        {
            for(int c=0; c<newcols; c++)
            {
                if(c<Second.Columns)
                {
                    I[r][c] = Second.ImageData[r][c];
                }
                else
                    I[r][c] = ImageData[r][c-Second.Columns];
            }
        }
        ImageData = I;
        Columns = newcols;
    }

    void V_Cat(ImageV& Second) {
        // Concatenate the second Image to the bottom of this image
        int newrows = Rows+Second.Rows;
        vector<vector<int>> I = vector<vector<int>>(newrows, vector<int>(Columns));

        if(Second.Columns!=Columns)
            Second.Resize(Second.Rows,Columns);
        
        for(int c=0; c<Columns; c++)
        {
            for(int r=0; r<newrows; r++)
            {
                if(r<Rows)
                    I[r][c] = ImageData[r][c];
                else
                    I[r][c] = Second.ImageData[r-Rows][c];   
            }
        }
        ImageData = I;
        Rows = newrows;

    }

    int Blend(ImageV& Second, ImageV& Target, double Alpha) {
        //Blend This image and the second image and copy the result 
        // in the Target image where 0<=Alpha<=1 is a blending factor
        // In this case Target = Alpha*This image + (1-Alpha)*Second image
        // Dont forget to resize the second image to have the same size as this image

        if(Alpha<0 || Alpha>1)
                return -1;

        if(Second.Rows != Rows || Second.Columns != Columns)
            Second.Resize(Rows,Columns);
        
        Target.ImageData = vector<vector<int>>(Rows, vector<int>(Columns));
        Target.Rows = Rows;
        Target.Columns = Columns;
        Target.MaxGray = MaxGray;
        Target.ImageLoaded = true;

        for(int r=0; r<Rows; r++)
        {
            for(int c=0; c<Columns; c++)
            {
                Target.ImageData[r][c] = ImageData[r][c] * Alpha + Second.ImageData[r][c]*(1-Alpha);
            }
        }

        return 0;
    }

    void CrossFade(ImageV& Second, double Step, string OutputPath = "") {
        // This function will crossfade the this image and second image and store each image 
        // in the path specified the parameter OutputPath 

        if (Step <= 0 || Step > 1)
            return;

        int k=0;
        double Alpha = 1;
        
        if(Second.Rows != Rows || Second.Columns != Columns)
            Second.Resize(Rows,Columns);

        while(Alpha >= 0)
        {
            ImageV Temp;
            Temp.ImageLoaded = false;
            if(Blend(Second,Temp,Alpha) == 0)
            {
                k++;
                string name = OutputPath + "crossfade" + to_string(k) + ".pgm";
                Temp.saveImage(name);
            }
            Alpha = Alpha-Step;
        }
    }

    void Subtract(ImageV& Second) {
        // Subtract Second Image from this image
        if(Second.Rows != Rows || Second.Columns != Columns)
            Second.Resize(Rows,Columns);

        for(int r=0; r<Rows; r++)
        {
            for(int c=0; c<Columns; c++)
            {
                ImageData[r][c] = ImageData[r][c] - Second.ImageData[r][c];
                if(ImageData[r][c] < 0)
                    ImageData[r][c] = 0;
            }
        }
    }

    double Similarity(ImageV& Tamplate) {
        //Compute similarity (cosine) between the template and this image
        double ANS = 0;
        double A=0,B=0;
        double dot = 0;

        if (Tamplate.Rows != Rows || Tamplate.Columns != Columns)
            Tamplate.Resize(Rows, Columns);
        //finding dot product
        for(int r=0; r<Rows; r++)
        {
            for(int c=0; c<Columns; c++)
            {
                dot += ImageData[r][c] * Tamplate.ImageData[r][c];
                A += ImageData[r][c] * ImageData[r][c];
                B += Tamplate.ImageData[r][c] * Tamplate.ImageData[r][c];
            }
        }
        double rootA = sqrt(A);
        double rootB = sqrt(B);

        ANS = dot/(rootA*rootB);

        return ANS;
    }
    int Classify(ImageV& AVE, ImageV& Template) {
        // Write code that will classify the image as a male or female face
        // Assume that the function will be used only for a frontal mugshort
        // This function will subtract an average image from the main image
        // and then compute cosine similarity of resulting image with a reference 
        //template image of a male. The image will be classified as a male is similarity 
        // value is large enough
        
        //subtracting average image from main image
        if(AVE.Rows != Rows || AVE.Columns != Columns)
            AVE.Resize(Rows,Columns);
        if (Template.Rows != Rows || Template.Columns != Columns)
            Template.Resize(Rows, Columns);
        for(int r=0; r<Rows; r++)
        {
            for(int c=0; c<Columns; c++)
            {
                ImageData[r][c] = ImageData[r][c] - AVE.ImageData[r][c];
                if(ImageData[r][c] < 0)
                    ImageData[r][c] = 0;
            }
        }
        double Ans = Similarity(Template);
        if(Ans>0.5)
            return 1;

        return 0;
    }
    void showMenu()
    {
        cout << "\n------------------- MENU -------------------\n";
        cout << " 1. Change brightness\n";
        cout << " 2. Negative\n";
        cout << " 3. Rotate\n";
        cout << " 4. Flip\n";
        cout << " 5. Stretch Contrast\n";
        cout << " 6. Crop\n";
        cout << " 7. Scale\n";
        cout << " 8. Resize\n";
        cout << " 9. Threshold\n";
        cout << " 10. Intesity Clip\n";
        cout << " 11. Filters\n";
        cout << " 12. Concatenate\n";
        cout << " 13. Blend\n";
        cout << " 14. Cross Fade\n";
        cout << " 15. Subtract\n";
        cout << " 16. Similarity\n";
        cout << " 17. Classify\n";
        cout << " 0. Exit\n";
        cout << "Enter your choice: ";
    }
    void showFlipMenu()
    {
        cout << "\n--- Flip ---\n";
        cout << " 1. Vertical flip\n";
        cout << " 2. Horizontal flip\n";
        cout << " 0. Back\n";
    }
    void showRotateMenu()
    {
        cout << "\n--- Rotate ---\n";
        cout << " 1. Rotate full\n";
        cout << " 2. Rotate clip\n";
        cout << " 0. Back\n";
    }
    void showFilterMenu()
    {
        cout << "\n--- Filters ---\n";
        cout << " 1. Median filter\n";
        cout << " 2. Max filter\n";
        cout << " 3. Min filter\n";
        cout << " 4. Spatial filter\n";
        cout << " 0. Back\n";
    }
    void showConcatMenu()
    {
        cout << "\n--- Concatenate ---\n";
        cout << " 1. Horizontal\n";
        cout << " 2. Vertical\n";
        cout << " 0. Back\n";
    }

};


int main() {
    ImageV Img[3];
    for (int i = 0; i < 3; i++)
    {
        Img[i].ImageLoaded = false;
        Img[i].ImageModified = false;
    }

    cout << "========= PF Project 1: Image Editor =========\n";

    // Keeps asking for a file name until the main image is loaded.
    string name;
    int result = -1;
    while (result != 0 && cin)
    {
        cout << "Enter the image file name : ";
        cin >> name;
        result = Img[0].loadImage(name);
        if (result == -1)
            cout << "Could not open the file.\n";
        else if (result == -2)
            cout << "This is not a plain PGM file.\n";
        else if (result == -3)
            cout << "The file ended too early.\n";
    }

    // NOTE: every option changes the current picture, so changes add up.
    int choice = -1;
    while (choice != 0 && cin)
    {
        Img[0].showMenu();
        cin >> choice;
        if (!cin) // the input was not a number
            break;

        // Options 12 to 17 need a second image (option 17 needs a third one too)
        if (choice >= 12 && choice <= 17)
        {
            int last = (choice == 17) ? 2 : 1;
            for (int k = 1; k <= last; k++)
            {
                string label = "second image";
                if (choice == 16)
                    label = "template image";
                else if (choice == 17 && k == 1)
                    label = "average image";
                else if (choice == 17 && k == 2)
                    label = "male template image";

                result = -1;
                while (result != 0 && cin)
                {
                    cout << "Enter the " << label << " file name: ";
                    cin >> name;
                    result = Img[k].loadImage(name);
                    if (result == -1)
                        cout << "Could not open the file.\n";
                    else if (result == -2)
                        cout << "This is not a plain PGM file.\n";
                    else if (result == -3)
                        cout << "The file ended too early.\n";
                }
            }
        }

        bool changed = true;
        int saveIndex = 0;

        switch (choice)
        {
        case 1:
        {
            double mul;
            int add;
            cout << "Enter the multiplier : ";
            cin >> mul;
            cout << "Enter the value to add : ";
            cin >> add;
            Img[0].ChangeB(mul, add);
            break;
        }
        case 2:
            Img[0].Negative();
            break;
        case 3:
        {
            int type;
            Img[0].showRotateMenu();
            cout << "Enter your choice: ";
            cin >> type;
            if (type == 1 || type == 2)
            {
                double theta;
                cout << "Enter the angle in degrees: ";
                cin >> theta;
                if (type == 1)
                    Img[0].RotateFull(theta);
                else
                    Img[0].RotateClip(theta);
            }
            else
                changed = false;
            break;
        }
        case 4:
        {
            int type;
            Img[0].showFlipMenu();
            cout << "Enter your choice: ";
            cin >> type;
            if (type == 1)
                Img[0].VFlip();
            else if (type == 2)
                Img[0].HFlip();
            else
                changed = false;
            break;
        }
        case 5:
            Img[0].StretchContrast();
            break;
        case 6:
        {
            int left, top, right, bottom;
            cout << "Enter Left column: ";
            cin >> left;
            cout << "Enter Top row: ";
            cin >> top;
            cout << "Enter Right column: ";
            cin >> right;
            cout << "Enter Bottom row: ";
            cin >> bottom;
            Img[0].Crop(left, top, right, bottom);
            break;
        }
        case 7:
        {
            double ratio;
            cout << "Enter the scale ratio (example 0.5 or 2): ";
            cin >> ratio;
            Img[0].Scale(ratio);
            break;
        }
        case 8:
        {
            int nr, nc;
            cout << "Enter the new number of rows: ";
            cin >> nr;
            cout << "Enter the new number of columns: ";
            cin >> nc;
            Img[0].Resize(nr, nc);
            break;
        }
        case 9:
        {
            int t;
            cout << "Enter the threshold: ";
            cin >> t;
            Img[0].Threshold(t);
            break;
        }
        case 10:
        {
            int low, high;
            cout << "Enter the low range: ";
            cin >> low;
            cout << "Enter the high range: ";
            cin >> high;
            Img[0].IntensityClip(low, high);
            break;
        }
        case 11:
        {
            int type;
            Img[0].showFilterMenu();
            cout << "Enter your choice: ";
            cin >> type;
            if (type >= 1 && type <= 3)
            {
                int size;
                cout << "Enter the neighborhood size : ";
                cin >> size;
                if (type == 1)
                    Img[0].MedianFilter(size);
                else if (type == 2)
                    Img[0].MaxFilter(size);
                else
                    Img[0].MinFilter(size);
            }
            else if (type == 4)
            {
                int size;
                cout << "Enter size of mask : ";
                cin >> size;
                vector<vector<double>> FilterMask(size, vector<double>(size, 1.0/(size*size)));
                Img[0].SpatialFilter(FilterMask);
            }
            else
                changed = false;
            break;
        }
        case 12:
        {
            int type;
            Img[0].showConcatMenu();
            cout << "Enter your choice: ";
            cin >> type;
            if (type == 1)
                Img[0].H_Cat(Img[1]);
            else if (type == 2)
                Img[0].V_Cat(Img[1]);
            else
                changed = false;
            break;
        }
        case 13:
        {
            double alpha;
            cout << "Enter alpha (0 to 1): ";
            cin >> alpha;
            if (Img[0].Blend(Img[1], Img[2], alpha) == 0)
                saveIndex = 2;
            else
            {
                cout << "Blend failed.\n";
                changed = false;
            }
            break;
        }
        case 14:
        {
            double step;
            string path;
            cout << "Enter the step : ";
            cin >> step;
            cout << "Enter the output folder : ";
            cin >> path;
            Img[0].CrossFade(Img[1], step, path);
            changed = false;
            break;
        }
        case 15:
            Img[0].Subtract(Img[1]);
            break;
        case 16:
            cout << "Cosine similarity = " << Img[0].Similarity(Img[1]) << "\n";
            changed = false;
            break;
        case 17:
            if (Img[0].Classify(Img[1], Img[2]) == 1)
                cout << "Result: MALE\n";
            else
                cout << "Result: FEMALE\n";
            changed = false;
            break;
        case 0:
            changed = false;
            break;
        default:
            cout << "Invalid choice.\n";
            changed = false;
        }

        if (changed)
        {
            cout << "Save the result as ";
            cin >> name;
            while ((name.length() < 5 || name.substr(name.length() - 4) != ".pgm") && cin)
            {
                cout << "The name must end with .pgm. Try again: ";
                cin >> name;
            }
            int r = Img[saveIndex].saveImage(name);
            if (r == 0)
                cout << "Saved. Open " << name << " in the PGM viewer to check it.\n";
            else if (r == -1)
                cout << "Could not create the file. Check the folder.\n";
            else
                cout << "Nothing to save (the image is not loaded).\n";
        }
    }

    cout << "Goodbye!\n";
    return 0;
}
