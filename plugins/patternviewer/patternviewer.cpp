// Copyright (C) 2025 The Qt Company Ltd.
// SPDX-License-Identifier: LicenseRef-Qt-Commercial OR BSD-3-Clause

#include "patternviewer.h"

#include "patterngraphicsview.h"

#include <QFileDialog>
#include <QLabel>
#include <QMainWindow>
#include <QToolBar>

#include <QColorSpace>
#include <QGraphicsRectItem>
#include <QGuiApplication>
#include <QIcon>
#include <QImageReader>
#include <QKeySequence>
#include <QPainter>
#include <QPixmap>
#include <QScreen>

#include <QDir>

#ifdef DOCUMENTVIEWER_PRINTSUPPORT
#  include <QPrinter>
#endif

using namespace Qt::StringLiterals;

static QStringList imageFormats()
{
    QStringList result;
    const QByteArrayList &allFormats = QImageReader::supportedImageFormats();
    for (const auto &format : allFormats) {
        if (format != "pdf" && format != "tif" && format != "cur") // duplicate/non-existent
            result.append("image/"_L1 + QLatin1StringView(format));
    }
    return result;
}

static QString msgOpen(const QString &name, const QImage &image)
{
    const QString description = image.colorSpace().isValid()
    ? image.colorSpace().description() : PatternViewer::tr("unknown");
    return PatternViewer::tr("Opened \"%1\", %2x%3, Depth: %4 (%5)")
                           .arg(QDir::toNativeSeparators(name))
                           .arg(image.width()).arg(image.height())
                           .arg(image.depth()).arg(description);
}

//! [init]
PatternViewer::PatternViewer()
    : m_zoomInAct(new QAction(this)),
      m_zoomOutAct(new QAction(this)),
      m_resetZoomAct(new QAction(this)),
      m_formats(imageFormats())
{
    connect(this, &AbstractViewer::uiInitialized, this, &PatternViewer::setupImageUi);
    QImageReader::setAllocationLimit(1024); // MB

    m_zoomInAct->setIcon(QIcon::fromTheme(QIcon::ThemeIcon::ZoomIn));
    m_zoomInAct->setShortcut(QKeySequence::ZoomIn);
    connect(m_zoomInAct, &QAction::triggered, this, &PatternViewer::zoomIn);

    m_zoomOutAct->setIcon(QIcon::fromTheme(QIcon::ThemeIcon::ZoomOut));
    m_zoomOutAct->setShortcut(QKeySequence::ZoomOut);
    connect(m_zoomOutAct, &QAction::triggered, this, &PatternViewer::zoomOut);

    m_resetZoomAct->setIcon(QIcon::fromTheme(QIcon::ThemeIcon::ZoomFitBest));
    m_resetZoomAct->setShortcut(QKeySequence(Qt::ControlModifier | Qt::Key_0));
    connect(m_resetZoomAct, &QAction::triggered, this, &PatternViewer::resetZoom);
}
//! [init]

PatternViewer::~PatternViewer() = default;

void PatternViewer::init(QFile *file, QWidget *parent, QMainWindow *mainWindow)
{
    m_patternView = new PatternGraphicsView();
    m_patternView->setFrameShape(QFrame::Box);
    m_patternView->setAlignment(Qt::AlignCenter);

    AbstractViewer::init(file, m_patternView, mainWindow);
    setTranslationBaseName("patternviewer"_L1);

    QToolBar *toolBar = addToolBar();
    toolBar->addAction(m_zoomInAct);
    toolBar->addAction(m_zoomOutAct);
    toolBar->addAction(m_resetZoomAct);

    retranslate();
}

void PatternViewer::retranslate()
{
    if (toolBars().isEmpty())
        return;
    toolBars().at(0)->setWindowTitle(tr("Images"));
    m_zoomInAct->setText(tr("Zoom &In"));
    m_zoomOutAct->setText(tr("Zoom &Out"));
    m_resetZoomAct->setText(tr("Reset Zoom"));
}

QStringList PatternViewer::supportedMimeTypes() const
{
    return m_formats;
}

QStringList PatternViewer::supportedExtensions() const
{
    QStringList formatList = QStringList();
    formatList.append(tr("bip"));

    return formatList;
}

void PatternViewer::clear()
{
    m_quiltingScene->clear();
    m_quiltingScene->setBackgroundBrush(QColor("#cccccc"));
    m_quiltingScene->update();
}

void PatternViewer::setupImageUi()
{
    // load the background image or .bip file
    openFile();
}

//! [open]
void PatternViewer::openFile()
{
#if QT_CONFIG(cursor)
    QGuiApplication::setOverrideCursor(Qt::WaitCursor);
#endif
    QString name = m_file->fileName();
    QString backgroundImageFilename = name;

    // first try to parse a .bip file
    for(QString &s: supportedExtensions()) {
        if(name.contains(s)) {
            // parse the .bip file
            if (!m_file->open(QIODevice::ReadOnly | QIODevice::Text)) {
                qWarning() << "Could not open file for reading:" << m_file->errorString();
                return;
            }

            QTextStream in(m_file.get());
            while (!in.atEnd()) {
                QString text = in.readLine();
                QRegularExpression re(tr("img=([\\w\\.]+)"));
                QRegularExpressionMatch match = re.match(text);

                QString foundName = match.captured(1);
                if(!foundName.isNull()) {
                    // search local dir for file specified
                    backgroundImageFilename = QFileInfo(m_file->fileName()).absoluteDir().filePath(foundName);
                } else {
                    qWarning() << "Could not find image file specified, defaulting to blank canvas" << m_file->errorString();
                }
            }
        }
    }

    // load image file for background
    QImageReader reader(backgroundImageFilename);
    const QImage imgFromFile = reader.read();

    QImage backgroundImage;
    if (imgFromFile.isNull()) {
        statusMessage(tr("Cannot read image file, defaulting to blank background"));
        backgroundImage = QImage(QSize(500,500), QImage::Format_RGBA8888);

    } else {
        backgroundImage = imgFromFile.colorSpace().isValid()
        ? imgFromFile.convertedToColorSpace(QColorSpace::SRgb)
        : imgFromFile;
    }

    // initialize graphics view

    m_quiltingScene = new QGraphicsScene();

    m_patternView->setObjectName(QStringLiteral("patternView"));
    m_patternView->setMouseTracking(true);
    m_patternView->setScene(m_quiltingScene);

    clear();

    const auto devicePixelRatio = m_patternView->devicePixelRatioF();
    m_imageSize = QSizeF(backgroundImage.size()) / devicePixelRatio;
    m_imageRect = QRectF(QPointF(0,0), m_imageSize).toRect();

    // render background image
    m_bgPixmap = QPixmap::fromImage(backgroundImage);
    m_bgPixmap.setDevicePixelRatio(devicePixelRatio);


    // how much to zoom in/out each click
    m_maxScaleFactor = 10 * m_initialScaleFactor;
    m_minScaleFactor = m_initialScaleFactor / 10;
    doSetScaleFactor(m_initialScaleFactor);

    statusMessage(msgOpen(name, imgFromFile));
#if QT_CONFIG(cursor)
    QGuiApplication::restoreOverrideCursor();
#endif

    maybeEnablePrinting();
}
//! [open]

void PatternViewer::setScaleFactor(qreal scaleFactor)
{
    if (!qFuzzyCompare(m_scaleFactor, scaleFactor))
        doSetScaleFactor(scaleFactor);
}

void PatternViewer::doSetScaleFactor(qreal scaleFactor)
{
    QTransform transform;
    transform.scale(scaleFactor, scaleFactor);

    auto newRect = transform.mapRect(m_imageRect);

    m_quiltingScene->clear();
    m_quiltingScene->setSceneRect(newRect);
    m_patternView->setFixedSize(newRect.size());

    m_patternView->setBackgroundBrush(
        m_bgPixmap.transformed(transform));

    // render transparent mask over background image
    // may also hold grid lines in future
    QGraphicsRectItem *bgMask = m_quiltingScene->addRect(newRect);
    bgMask->setBrush(QBrush(Qt::white));
    bgMask->setPen(QPen(Qt::black));
    bgMask->setOpacity(0.5);

    m_quiltingScene->update(newRect);
    m_scaleFactor = scaleFactor;
    enableZoomActions();
}

void PatternViewer::zoomIn()
{
    setScaleFactor(m_scaleFactor * 1.25);
}

void PatternViewer::zoomOut()
{
    setScaleFactor(m_scaleFactor * 0.8);
}

void PatternViewer::resetZoom()
{
    setScaleFactor(m_initialScaleFactor);
}

bool PatternViewer::hasContent() const
{
    return true;
}

void PatternViewer::enableZoomActions()
{
    m_resetZoomAct->setEnabled(!qFuzzyCompare(m_scaleFactor, m_initialScaleFactor));
    m_zoomInAct->setEnabled(m_scaleFactor < m_maxScaleFactor);
    m_zoomOutAct->setEnabled(m_scaleFactor > m_minScaleFactor);
}

#ifdef DOCUMENTVIEWER_PRINTSUPPORT
void PatternViewer::printDocument(QPrinter *printer) const
{
    if (!hasContent())
        return;

    QPainter painter(printer);
    QPixmap pixmap = m_patternView->pixmap();
    QRect rect = painter.viewport();
    QSize size = pixmap.size();
    size.scale(rect.size(), Qt::KeepAspectRatio);
    painter.setViewport(rect.x(), rect.y(), size.width(), size.height());
    painter.setWindow(pixmap.rect());
    painter.drawPixmap(0, 0, pixmap);
}
#endif // DOCUMENTVIEWER_PRINTSUPPORT
