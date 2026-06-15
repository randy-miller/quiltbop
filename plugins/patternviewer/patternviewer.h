// Copyright (C) 2025 The Qt Company Ltd.
// SPDX-License-Identifier: LicenseRef-Qt-Commercial OR BSD-3-Clause

#ifndef PATTERNVIEWER_H
#define PATTERNVIEWER_H

#include "patterngraphicsview.h"
#include "viewerinterfaces.h"

#include <QGraphicsView>
#include <QSizeF>

QT_FORWARD_DECLARE_CLASS(QLabel)

class PatternViewer : public ViewerInterface
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID "com.mir.quiltbop.QuiltBop" FILE "patternviewer.json")
    Q_INTERFACES(ViewerInterface)
public:
    Q_DISABLE_COPY_MOVE(PatternViewer)

    PatternViewer();
    ~PatternViewer() override;

    void init(QFile *file, QWidget *parent, QMainWindow *mainWindow) override;
    QString viewerName() const override { return QLatin1StringView(staticMetaObject.className()); };
    QStringList supportedMimeTypes() const override;
    QStringList supportedExtensions() const override;
    bool hasContent() const override;
    QByteArray saveState() const override { return {}; }
    bool restoreState(QByteArray &) override { return true; }
    bool supportsOverview() const override { return false; }

#ifdef DOCUMENTVIEWER_PRINTSUPPORT
protected:
    void printDocument(QPrinter *printer) const override;
#endif // DOCUMENTVIEWER_PRINTSUPPORT

private slots:
    void setupImageUi();
    void clear();
    void zoomIn();
    void zoomOut();
    void resetZoom();

private:
    void retranslate() override;
    void openFile();
    void setScaleFactor(qreal scaleFactor);
    void doSetScaleFactor(qreal scaleFactor);
    void enableZoomActions();

    QGraphicsScene *m_quiltingScene;
    PatternGraphicsView *m_patternView;

    QAction *m_zoomInAct{};
    QAction *m_zoomOutAct{};
    QAction *m_resetZoomAct{};
    QStringList m_formats;
    qreal m_scaleFactor = 1;
    qreal m_initialScaleFactor = 1;
    qreal m_minScaleFactor = 1;
    qreal m_maxScaleFactor = 1;
    QSizeF m_imageSize;
    QRect m_imageRect;
    QPixmap m_bgPixmap;
};

#endif //PATTERNVIEWER_H
