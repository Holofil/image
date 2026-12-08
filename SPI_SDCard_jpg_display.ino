 /**
 * @file      SPI_SDCard.ino
 * @author    Lewis He (lewishe@outlook.com)
 * @license   MIT
 * @copyright Copyright (c) 2024  Shenzhen Xin Yuan Electronic Technology Co., Ltd
 * @date      2024-01-30
 * @note      Example demonstrates how to use SPI, sketch demonstrates connecting SD card as SPI device
 *
 * Connect the SD card to the following pins:
 * | SD Card | 1.47 Inch | 1.91 Inch | 2.41    |
 * | ------- | --------- | --------- | ------- |
 * | MISO    | 47        | 15        | onboard |
 * | MOSI    | 39        | 14        | onboard |
 * | SCK     | 39        | 13        | onboard |
 * | CS      | 9         | 12        | onboard |
 */
 

//#define DEST_FS_USES_FFAT
#define DEST_FS_USES_SD
//#include <ESP32-targz.h>

#include <LilyGo_AMOLED.h>
#include <LV_Helper.h>
#include <JPEGDecoder.h>


LilyGo_Class amoled;

lv_obj_t *label;


void listDir(fs::FS &fs, const char *dirname, uint8_t levels)
{
    Serial.printf("Listing directory: %s\n", dirname);

    File root = fs.open(dirname);
    if (!root) {
        Serial.println("Failed to open directory");
        return;
    }
    if (!root.isDirectory()) {
        Serial.println("Not a directory");
        return;
    }

    File file = root.openNextFile();
    while (file) {
        if (file.isDirectory()) {
            Serial.print("  DIR : ");
            Serial.println(file.name());
            if (levels) {
                listDir(fs, file.path(), levels - 1);
            }
        } else {
            Serial.print("  FILE: ");
            Serial.print(file.name());
            Serial.print("  SIZE: ");
            Serial.println(file.size());
        }
        file = root.openNextFile();
    }
}

void createDir(fs::FS &fs, const char *path)
{
    Serial.printf("Creating Dir: %s\n", path);
    if (fs.mkdir(path)) {
        Serial.println("Dir created");
    } else {
        Serial.println("mkdir failed");
    }
}

void removeDir(fs::FS &fs, const char *path)
{
    Serial.printf("Removing Dir: %s\n", path);
    if (fs.rmdir(path)) {
        Serial.println("Dir removed");
    } else {
        Serial.println("rmdir failed");
    }
}

void readFile(fs::FS &fs, const char *path)
{
    Serial.printf("Reading file: %s\n", path);

    File file = fs.open(path);
    if (!file) {
        Serial.println("Failed to open file for reading");
        return;
    }

    Serial.print("Read from file: ");
    while (file.available()) {
        Serial.write(file.read());
    }
    file.close();
}

void writeFile(fs::FS &fs, const char *path, const char *message)
{
    Serial.printf("Writing file: %s\n", path);

    File file = fs.open(path, FILE_WRITE);
    if (!file) {
        Serial.println("Failed to open file for writing");
        return;
    }
    if (file.print(message)) {
        Serial.println("File written");
    } else {
        Serial.println("Write failed");
    }
    file.close();
}

void appendFile(fs::FS &fs, const char *path, const char *message)
{
    Serial.printf("Appending to file: %s\n", path);

    File file = fs.open(path, FILE_APPEND);
    if (!file) {
        Serial.println("Failed to open file for appending");
        return;
    }
    if (file.print(message)) {
        Serial.println("Message appended");
    } else {
        Serial.println("Append failed");
    }
    file.close();
}

void renameFile(fs::FS &fs, const char *path1, const char *path2)
{
    Serial.printf("Renaming file %s to %s\n", path1, path2);
    if (fs.rename(path1, path2)) {
        Serial.println("File renamed");
    } else {
        Serial.println("Rename failed");
    }
}

void deleteFile(fs::FS &fs, const char *path)
{
    Serial.printf("Deleting file: %s\n", path);
    if (fs.remove(path)) {
        Serial.println("File deleted");
    } else {
        Serial.println("Delete failed");
    }
}

void testFileIO(fs::FS &fs, const char *path)
{
    File file = fs.open(path);
    static uint8_t buf[512];
    size_t len = 0;
    uint32_t start = millis();
    uint32_t end = start;
    if (file) {
        len = file.size();
        size_t flen = len;
        start = millis();
        while (len) {
            size_t toRead = len;
            if (toRead > 512) {
                toRead = 512;
            }
            file.read(buf, toRead);
            len -= toRead;
        }
        end = millis() - start;
        Serial.printf("%u bytes read for %u ms\n", flen, end);
        file.close();
    } else {
        Serial.println("Failed to open file for reading");
    }


    file = fs.open(path, FILE_WRITE);
    if (!file) {
        Serial.println("Failed to open file for writing");
        return;
    }

    size_t i;
    start = millis();
    for (i = 0; i < 2048; i++) {
        file.write(buf, 512);
    }
    end = millis() - start;
    Serial.printf("%u bytes written for %u ms\n", 2048 * 512, end);
    file.close();
}



void setup()
{
    Serial.begin(115200);

    bool rslt = false;

    // Begin LilyGo  1.47 Inch AMOLED board class
    //rslt = amoled.beginAMOLED_147();


    // Begin LilyGo  1.91 Inch AMOLED board class
    //rslt =  amoled.beginAMOLED_191();

    // Begin LilyGo  2.41 Inch AMOLED board class
    //rslt =  amoled.beginAMOLED_241();

    // Automatically determine the access device
    rslt = amoled.begin();

    if (!rslt) {
        while (1) {
            Serial.println("The board model cannot be detected, please raise the Core Debug Level to an error");
            delay(1000);
        }
    }

    // Call to install SD card
    bool mounted = amoled.installSD();

    // In addition to using the default Pin, you can also customize the Pin
    // bool mounted = amoled.installSD(miso,  mosi,  sclk,  cs);

   

    // Register lvgl helper
    beginLvglHelper(amoled);

    label = lv_label_create(lv_scr_act());
    lv_label_set_recolor(label, true);                 //Enable re-coloring by commands in the text
    lv_obj_set_style_text_font(label, &lv_font_montserrat_20, 0);
    lv_obj_set_width(label, LV_PCT(80));
    if (!mounted) {
        lv_label_set_long_mode(label, LV_LABEL_LONG_SCROLL_CIRCULAR); //Circular scroll
        lv_label_set_text(label, "#ff0000 SD card installation failed, please confirm the SD card connection!!#");
        lv_obj_center(label);
        return;

    } else {
        uint32_t size = SD.cardSize() / (1024 * 1024);
        uint32_t totalBytes = SD.totalBytes() / (1024 * 1024);
        uint32_t usedBytes = SD.usedBytes() / (1024 * 1024);


        lv_label_set_text_fmt(label,
                              "#00ff00 SD card installation Succeed#\nSD Card Size: %lluMB\nTotal space: %lluMB\nUsed space: %lluMB\nThe rest of the SD operation output is in Serial, please open the Serial monitor to view\n",
                              size, totalBytes, usedBytes);
        lv_obj_center(label);
        lv_task_handler();
    }
 lv_obj_t *img_obj = lv_img_create(lv_scr_act());
//  lv_obj_set_size(img_obj, 536, 240); // Adjust size as needed
  //lv_obj_align(img_obj, LV_ALIGN_CENTER, 0, 0);
  // Set the image source (replace "your_image.jpg" with your filename)
  lv_img_set_src(img_obj, "A:/00006.jpg");

  // Create an image object
/*  lv_obj_t *img_obj = lv_img_create(lv_scr_act());
//  lv_obj_set_size(img_obj, 536, 240); // Adjust size as needed
  //lv_obj_align(img_obj, LV_ALIGN_CENTER, 0, 0);
  // Set the image source (replace "your_image.jpg" with your filename)
  lv_img_set_src(img_obj, "A:/00006.jpg");
  lv_img_set_zoom(img_obj, 256);
//    lv_image_set_scale(img_obj, 128);
*/

/*lv_obj_t *img_obj = lv_img_create(lv_scr_act());
int32_t screen_width = lv_disp_get_hor_res(NULL);
int32_t screen_height = lv_disp_get_ver_res(NULL);
lv_img_set_src(img_obj, "A:/00006.jpg");

lv_img_dsc_t *img_dsc = (lv_img_dsc_t *)lv_img_get_src(img_obj);
int32_t img_width = img_dsc->header.w;
int32_t img_height = img_dsc->header.h;
int32_t target_width = (screen_width * 100) / 100;
int32_t target_height = (766 * target_width) / 1958;
lv_obj_set_size(img_obj, target_width, target_height);

Serial.printf("\n $$$ screen width=%d screen height=%d  Image width = %d, image height = %d, target witdh = %d, target height = %d", screen_width, screen_height, img_width, img_height, target_width, target_height);
*/

/*  File jpegFile = SD.open("/00006.jpg", FILE_READ);  // or, file handle reference for SD library
 
  if ( !jpegFile ) {
    Serial.print("ERROR: File \""); Serial.print("A:/00006.jpg"); Serial.println ("\" not found!");
    return;
  }

  // Use one of the following methods to initialise the decoder:
  bool decoded = JpegDec.decodeSdFile(jpegFile);  // Pass the SD file handle to the decoder,
  //bool decoded = JpegDec.decodeSdFile(filename);  // or pass the filename (String or character array)

  if (decoded) {
    Serial.printf("\n $$$$ The image width is= %d, height=%d", JpegDec.width, JpegDec.height);
   }

lv_img_dsc_t img_dsc;

    img_dsc.header.always_zero = 0,
    img_dsc.header.w = JpegDec.width,
    img_dsc.header.h = JpegDec.height,
    img_dsc.header.cf = LV_IMG_CF_TRUE_COLOR,
    img_dsc.data =  (uint8_t *)JpegDec.pImage,
    img_dsc.data_size = JpegDec.width * JpegDec.height * 2; // for RGB565
*/
/*lv_img_dsc_t img_dsc = {
    .header.always_zero = 0,
    .header.w = JpegDec.width,
    .header.h = JpegDec.height,
    .header.cf = LV_IMG_CF_TRUE_COLOR,
    .data = JpegDec.jpg_data,
    .data_size = JpegDec.width * JpegDec.height * 2; // for RGB565
};
*/

/*lv_obj_t *img_obj = lv_img_create(lv_scr_act());
lv_img_set_src(img_obj, &img_dsc);
lv_img_set_zoom(img_obj, 256); // ~1.5x
*/
//listDir(SD, "/", 1);
}

void loop()
{
   lv_task_handler();
   //Serial.println("hello3");
  delay(1000);
  //  delay(2);
}





















