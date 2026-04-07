#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <opencv2/opencv.hpp>
#include <GalaxyIncludes.h>
#include <iostream>

using namespace std;
using namespace cv;


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_bIsColor(false)
    , m_nImageHeight(0)
    , m_nImageWidth(0)
    // , m_pImage(NULL)
    , m_pBmpInfo(NULL)
    , m_pImageBuffer(NULL)
{
    ui->setupUi(this);


    //连接信号和槽函数
    connect(ui->open_camera, &QPushButton::clicked, this, &MainWindow::on_open_camera_clicked);
    connect(ui->close_camera, &QPushButton::clicked, this, &MainWindow::on_close_camera_clicked);
    connect(ui->start_acquisition, &QPushButton::clicked, this, &MainWindow::on_start_acquisition_clicked);
    connect(ui->stop_acquisition, &QPushButton::clicked, this, &MainWindow::on_stop_acquisition_clicked);

    //大恒API库调用
    try
    {
        //初始化设备
        IGXFactory::GetInstance().Init();

        m_pCaptureEventHandler = new CSampleCaptureEventHandler();

        //更新界面
        UpdateUI();
    }
    catch (CGalaxyException& e)
    {
        if (m_pCaptureEventHandler != NULL)
        {
            delete m_pCaptureEventHandler;
            m_pCaptureEventHandler = NULL;
        }
        return;

    }
    catch (std::exception& e)
    {
        if (m_pCaptureEventHandler != NULL)
        {
            delete m_pCaptureEventHandler;
            m_pCaptureEventHandler = NULL;
        }
        return;

    }

}


MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::UpdateUI()
{
    ui->open_camera->setEnabled(!m_bIsOpen);
    ui->close_camera->setEnabled(m_bIsOpen);
    ui->start_acquisition->setEnabled(m_bIsOpen && !m_bIsSnap);
    ui->stop_acquisition->setEnabled(m_bIsOpen && m_bIsSnap);
}


void MainWindow::addDevicePtr(CGXDevicePointer& objCGXDevicePointer)
{
    if (objCGXDevicePointer.IsNull())
    {
        throw std::runtime_error("Argument is error");
    }

    memset(m_chBmpBuf, 0, sizeof(m_chBmpBuf));
    gxstring strValue = "";

    //获得图像宽度、高度等

    m_nImageWidth = (int64_t)objCGXDevicePointer->GetRemoteFeatureControl()->GetIntFeature("Width")->GetValue();
    m_nImageHeight = (int64_t)objCGXDevicePointer->GetRemoteFeatureControl()->GetIntFeature("Height")->GetValue();

    // //获取是否为彩色相机
    // __IsSupportColor(objCGXDevicePointer, m_bIsColor);

    // if (m_bIsColor)
    // {
    //     __ColorPrepareForShowImg();
    // }
    // else
    // {
    //     __MonoPrepareForShowImg();
    // }
}
//---------------------------------------------------------------------------------
/**
\brief   析构函数
\return  无
*/
//----------------------------------------------------------------------------------
// MainWindow::~MainWindow()
// {

// }

//----------------------------------------------------------------------------------
/**
\brief     判断PixelFormat是否为8位
\param     emPixelFormatEntry 图像数据格式
\return    true为8为数据，false为非8位数据
*/
//----------------------------------------------------------------------------------
bool MainWindow::__IsPixelFormat8(GX_PIXEL_FORMAT_ENTRY emPixelFormatEntry)
{
    bool bIsPixelFormat8 = false;
    const unsigned  PIXEL_FORMATE_BIT = 0x00FF0000;  ///<用于与当前的数据格式进行与运算得到当前的数据位数
    unsigned uiPixelFormatEntry = (unsigned)emPixelFormatEntry;
    if ((uiPixelFormatEntry & PIXEL_FORMATE_BIT) == GX_PIXEL_8BIT)
    {
        bIsPixelFormat8 = true;
    }
    return bIsPixelFormat8;
}

//----------------------------------------------------------------------------------
/**
\brief     通过GX_PIXEL_FORMAT_ENTRY获取最优Bit位
\param     emPixelFormatEntry 图像数据格式
\return    最优Bit位
*/
//----------------------------------------------------------------------------------
GX_VALID_BIT_LIST MainWindow::GetBestValudBit(GX_PIXEL_FORMAT_ENTRY emPixelFormatEntry)
{
    GX_VALID_BIT_LIST emValidBits = GX_BIT_0_7;
    switch (emPixelFormatEntry)
    {
    case GX_PIXEL_FORMAT_MONO8:
    case GX_PIXEL_FORMAT_BAYER_GR8:
    case GX_PIXEL_FORMAT_BAYER_RG8:
    case GX_PIXEL_FORMAT_BAYER_GB8:
    case GX_PIXEL_FORMAT_BAYER_BG8:
    {
        emValidBits = GX_BIT_0_7;
        break;
    }
    case GX_PIXEL_FORMAT_MONO10:
    case GX_PIXEL_FORMAT_BAYER_GR10:
    case GX_PIXEL_FORMAT_BAYER_RG10:
    case GX_PIXEL_FORMAT_BAYER_GB10:
    case GX_PIXEL_FORMAT_BAYER_BG10:
    {
        emValidBits = GX_BIT_2_9;
        break;
    }
    case GX_PIXEL_FORMAT_MONO12:
    case GX_PIXEL_FORMAT_BAYER_GR12:
    case GX_PIXEL_FORMAT_BAYER_RG12:
    case GX_PIXEL_FORMAT_BAYER_GB12:
    case GX_PIXEL_FORMAT_BAYER_BG12:
    {
        emValidBits = GX_BIT_4_11;
        break;
    }
    case GX_PIXEL_FORMAT_MONO14:
    {
        //暂时没有这样的数据格式待升级
        break;
    }
    case GX_PIXEL_FORMAT_MONO16:
    case GX_PIXEL_FORMAT_BAYER_GR16:
    case GX_PIXEL_FORMAT_BAYER_RG16:
    case GX_PIXEL_FORMAT_BAYER_GB16:
    case GX_PIXEL_FORMAT_BAYER_BG16:
    {
        //暂时没有这样的数据格式待升级
        break;
    }
    default:
        break;
    }
    return emValidBits;
}

void MainWindow::on_open_camera_clicked()
{
    //初始化
    IGXFactory::GetInstance().Init();
    //枚举设备
    gxdeviceinfo_vector vectorDeviceInfo;
    IGXFactory::GetInstance().UpdateDeviceList(1000, vectorDeviceInfo);
    if (0 == vectorDeviceInfo.size())
    {
        cout << "无可用设备!" << endl;
        //break;
    }

    //打开第一台设备以及设备下面第一个流
    CGXDevicePointer ObjDevicePtr = IGXFactory::GetInstance().OpenDeviceBySN(
        vectorDeviceInfo[0].GetSN(),
        GX_ACCESS_EXCLUSIVE);



    CGXStreamPointer ObjStreamPtr = ObjDevicePtr->OpenStream(0);

    //获取远端设备属性控制器
    CGXFeatureControlPointer ObjFeatureControlPtr = ObjDevicePtr->GetRemoteFeatureControl();

}

void MainWindow::on_close_camera_clicked()
{

}

void MainWindow::Show(CImageDataPointer& objCImageDataPointer)
{

}


void MainWindow::on_start_acquisition_clicked()
{

}


void MainWindow::on_stop_acquisition_clicked()
{

}

