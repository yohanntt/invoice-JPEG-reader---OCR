
#include <iostream>
#include <fstream>
#include <filesystem>
#include <opencv2/opencv.hpp>
#include <tesseract/baseapi.h>
#include <leptonica/allheaders.h>
#include <string>
#include <regex>

using namespace std;
using namespace cv;
namespace fs = std::__fs::filesystem;

/* 
bool check_for_match(string text, Mat image2){
    regex invoicePattern("MTL[0-9]{5}");
            sregex_iterator begin(text.begin(), text.end(), invoicePattern);
            sregex_iterator end;
            smatch match;
            bool isMatched =  false;
            for (sregex_iterator i = begin; i != end; ++i) {
                match = *i;
                isMatched = true;
            }
        return isMatched;
};
    */
void zoomer(Mat &img){
    double zoom_factor = 2.0;
    Mat zoomed_image;
    Size newSize(static_cast<int>(img.cols * zoom_factor),
                     static_cast<int>(img.rows * zoom_factor));
    resize(img, zoomed_image, newSize, 0,0, INTER_LINEAR);    
};

string to_text(Mat img){
    string text;
        tesseract::TessBaseAPI *ocr = new tesseract::TessBaseAPI();
        //intializes the object to the english languages
        ocr->Init(NULL, "eng", tesseract::OEM_LSTM_ONLY);
        //segments the image PSM_AUTO || PASM_N{1...13} tells the mode of segmentation
        ocr->SetPageSegMode(tesseract::PSM_AUTO_OSD);
        //setting the image
        ocr->SetImage(img.data, img.cols, img.rows, 3, img.step);
        //ocr->SetImage(image.data, image.cols, image.rows, 3, image.step);
        text = string(ocr->GetUTF8Text());
        ocr->End();
        delete ocr;
        return text;
};

int main (int argc, char** argv){
    string directoryPath;
    string outputText;                                           
    string invoiceNum;
    string newFileName;
    string newFilePath;
     
    cout << "Enter the absolute path to the directory: ";
    cin >> directoryPath;


    try
    {
        //check if given path is a directory
        if(fs::is_directory(directoryPath)){
            for(const auto& entry : fs::directory_iterator(directoryPath)){
                //check if given entry is a regular file //"/Users/yohannthobytimothee/Desktop/INV_IMG"
                if(fs::is_regular_file(entry.path())){
                    string filePath = entry.path().string();
                    cout << "Processing file: " << filePath << endl;
                    Mat invertedImage;
                    Mat image = imread(filePath, IMREAD_COLOR);
                    
                    if(image.empty()){
                        cerr << "could not open or find image: " << filePath << endl;
                        continue;
                    }
                    bitwise_not(image, invertedImage);
                    outputText = to_text(invertedImage);

                    /*
                    
                    tesseract::TessBaseAPI *ocr = new tesseract::TessBaseAPI();
                    //intializes the object to the english languages
                    ocr->Init(NULL, "eng", tesseract::OEM_LSTM_ONLY);
                    //segments the image PSM_AUTO || PASM_N{1...13} tells the mode of segmentation
                    ocr->SetPageSegMode(tesseract::PSM_AUTO_OSD);
                    //setting the image
                    ocr->SetImage(invertedImage.data, invertedImage.cols, invertedImage.rows, 3, invertedImage.step);
                    //ocr->SetImage(image.data, image.cols, image.rows, 3, image.step);
                    outputText = string(ocr->GetUTF8Text());
                    ocr->End();
                    delete ocr;
                    */
                    regex invoicePattern("MTL[0-9]{5}");
                    sregex_iterator begin(outputText.begin(), outputText.end(), invoicePattern);
                    sregex_iterator end;
                    smatch match;
                    bool isMatched =  false;
                    for (sregex_iterator i = begin; i != end; ++i) {
                         match = *i;
                         isMatched = true;
                    }

                     
                     if(isMatched){
                        invoiceNum = match.str();
                        newFileName = invoiceNum + entry.path().extension().string();
                        newFilePath = (entry.path().parent_path() / newFileName).string();
                        fs::rename(filePath, newFilePath);
                     }else {
                        //invoice retrieval was not successful so a zoom is applied
                        zoomer(invertedImage);
                        outputText = to_text(invertedImage);
                        sregex_iterator begin(outputText.begin(), outputText.end(), invoicePattern);
                        sregex_iterator end;
                        for (sregex_iterator i = begin; i != end; ++i) {
                            match = *i;
                            isMatched = true;
                        }
                        if(!isMatched){
                            invoiceNum = "????";
                            
                        }
                        newFileName = invoiceNum +  entry.path().extension().string();
                        newFilePath = (entry.path().parent_path() / newFileName).string();
                        fs::rename(filePath, newFilePath);
                        
                     }
                        

                }
            }
        }else {
            cerr << "The given path is not a directory" << endl;
        }
    }
    catch(const fs::filesystem_error& e)
    {
       cerr << "Filesystem error: " << e.what() << endl;
    }
    


    return 0;
}



