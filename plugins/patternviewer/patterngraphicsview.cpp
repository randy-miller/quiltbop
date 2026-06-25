#include "patterngraphicsview.h"

#include <QGraphicsItem>

QGraphicsEllipseItem *m_previewPoint;

PatternGraphicsView::PatternGraphicsView() : QGraphicsView() {

}

PatternGraphicsView::~PatternGraphicsView() {

}

bool isSetup = false;

QLineF extendLine(QLineF line, qreal extendStartBy, qreal extendEndBy) {
    // Get unit vector direction (dx and dy)
    qreal dx = line.dx();
    qreal dy = line.dy();

    // Extend the start point in the reverse direction
    QPointF newP1(line.x1() - (dx * extendStartBy), line.y1() - (dy * extendStartBy));

    // Extend the end point in the forward direction
    QPointF newP2(line.x2() + (dx * extendEndBy), line.y2() + (dy * extendEndBy));

    return QLineF(newP1, newP2);
}



void PatternGraphicsView::setScene(QGraphicsScene *scene) {
    QGraphicsView::setScene(scene);

    m_cursorRadius = 4;
    m_pointPen = QPen(Qt::black, Qt::PenStyle::DotLine);
    m_pointPen.setWidth(2);
    m_pointBrush = QBrush(Qt::gray, Qt::BrushStyle::SolidPattern);

    m_linePen = QPen(Qt::red);
    m_linePen.setWidth(6);
    m_guidePen = QPen(Qt::lightGray, Qt::PenStyle::DashLine);

    m_highlightPen = QPen(Qt::white);
    m_highlightPen.setWidth(4);

    QMetaObject::invokeMethod(qApp, [this] {
        isSetup = true;
        // define cursor (mouse point, + vector being drawn
        QList<QGraphicsItem *> cursorItems;

        m_previewGuide = this->scene()->addLine(QLineF());
        cursorItems << m_previewGuide;

        m_previewLine = this->scene()->addLine(QLineF());
        cursorItems << m_previewLine;

        m_previewStartPoint = this->scene()->addEllipse(QRectF(0,0,0,0));
        cursorItems << m_previewStartPoint;

        m_previewEndPoint = this->scene()->addEllipse(QRectF(0,0,0,0));
        cursorItems << m_previewEndPoint;

        m_previewAnchorPoint = this->scene()->addEllipse(QRectF(0,0,0,0));
        cursorItems << m_previewAnchorPoint;

        m_cursor = this->scene()->createItemGroup(cursorItems);

        m_highlightedLine = this->scene()->addLine(QLineF());

        auto rect = this->scene()->sceneRect();

        QPolygonF borderPoly;
        borderPoly << rect.topLeft() << rect.topRight() << rect.bottomRight() << rect.bottomLeft();

        addPiece(borderPoly);
        isSetup = false;

    }, Qt::QueuedConnection);

}

void PatternGraphicsView::addPiece(const QPolygonF &piece) {
    auto *pieceItem = this->scene()->addPolygon(piece);

    pieceItem->setPen(QPen(Qt::blue));
    pieceItem->setBrush(Qt::NoBrush);

    m_pieces << pieceItem;
    if(!isSetup) {
        m_currentAction.subdivisions << pieceItem;
    }
}

void PatternGraphicsView::drawPreview(QLineF &drawnLine, QLineF &guideLine) {
    m_previewLine->setLine(drawnLine);
    m_previewGuide->setLine(guideLine);

    auto startPoint = guideLine.p1();
    auto endPoint = guideLine.p2();
    auto startPointRect = QRectF(
        QPointF(startPoint.x() - m_cursorRadius, startPoint.y() - m_cursorRadius),
        QSizeF(2 * m_cursorRadius, 2 * m_cursorRadius));
    auto endPointRect = QRectF(
        QPointF(endPoint.x() - m_cursorRadius, endPoint.y() - m_cursorRadius),
        QSizeF(2 * m_cursorRadius, 2 * m_cursorRadius));

    auto anchorRect =
        QRectF(QPointF(m_anchorPoint.x() - m_cursorRadius,
                       m_anchorPoint.y() - m_cursorRadius), // top-left point
               QSizeF(2 * m_cursorRadius, 2 * m_cursorRadius));
    m_previewAnchorPoint->setRect(anchorRect);

    m_previewStartPoint->setRect(startPointRect);
    m_previewStartPoint->setPen(m_pointPen);
    m_previewStartPoint->setBrush(m_pointBrush);

    m_previewEndPoint->setRect(endPointRect);
    m_previewEndPoint->setPen(m_pointPen);
    m_previewEndPoint->setBrush(m_pointBrush);

    m_previewLine->setPen(m_linePen);
    m_previewGuide->setPen(m_guidePen);
}

bool PatternGraphicsView::highlightLineUnderCursor() {

    QList<QLineF> coveredLines;
    for(auto piece: m_pieces) {
        auto poly = piece->polygon();
        for(int i = 0; i < poly.size(); ++i) {
            int nextIndex = i+1;
            nextIndex = nextIndex < poly.size() ? nextIndex : 0;

            auto polyLine = QLineF(poly[i], poly[nextIndex]);
            auto angle = polyLine.angle();
            auto cursorLine = QLineF();
            cursorLine.setP1(m_cursorPoint);
            cursorLine.setAngle(angle + 90);
            cursorLine.setLength(1);
            auto cursorLineExtended = extendLine(cursorLine, 3, 3);
            QPointF point;
            if(polyLine.intersects(cursorLineExtended, &point) == QLineF::BoundedIntersection) {
                coveredLines << polyLine;
            }
        }
    }

    if(coveredLines.isEmpty())
        return false;

    // sort by length
    std::sort(coveredLines.begin(), coveredLines.end(),
        [](const QLineF &a, const QLineF &b) {
            return a.length() < b.length();
        });

    // highlight the shortest covered line
    m_highlightedLine->setLine(coveredLines[0]);
    m_highlightedLine->setPen(m_highlightPen);

    return true;
}

void PatternGraphicsView::mouseMoveEvent(QMouseEvent *e) {
    QGraphicsView::mouseMoveEvent(e);

    const auto x = e->pos().rx();
    const auto y = e->pos().ry();
    m_cursorPoint = QPointF(x, y);

    if (m_drawing) {
        if (m_anchorPoint != m_cursorPoint) {
            auto drawnLine = QLineF(m_anchorPoint, m_cursorPoint);
            auto guideLine = QLineF(drawnLine);

            QList<QPolygonF> subdivisions;
            QList<QGraphicsPolygonItem *> removals;

            // get guide line & its newly delineated polygons
            extendToBounds(guideLine, subdivisions, removals);
            // keep track of polygons currently defined and replaced
            m_currentAction.subdivisionPolys = subdivisions;
            m_currentAction.removals = removals;

            drawPreview(drawnLine, guideLine);
        }
    } else {
        if(!highlightLineUnderCursor()) {
            m_highlightedLine->setLine(QLineF());
            m_highlightedLine->setPen(Qt::NoPen);
        }
    }

    // qDebug() << "got event [" << e->pos().rx() << "," << e->pos().ry() << "]";
}

void PatternGraphicsView::mousePressEvent(QMouseEvent *e) {
    if(e->isBeginEvent() && !m_drawing) {
        auto button = e->button();
        if(button == Qt::MouseButton::LeftButton) {
            m_drawing = true;
            m_anchorPoint = e->position();
        } else {
            deleteHighlightedLine();
        }
    }
}

void PatternGraphicsView::deleteHighlightedLine() {
    // find polygons that overlap highlighted lines
    // create polygon from union
    // remove original polygons
}

void PatternGraphicsView::resetPreview()
{
    m_previewStartPoint->setBrush(Qt::NoBrush);
    m_previewStartPoint->setPen(Qt::NoPen);

    m_previewAnchorPoint->setPen(Qt::NoPen);

    m_previewEndPoint->setBrush(Qt::NoBrush);
    m_previewEndPoint->setPen(Qt::NoPen);

    m_previewLine->setPen(Qt::NoPen);
    m_previewGuide->setPen(Qt::NoPen);
}

void PatternGraphicsView::mouseReleaseEvent(QMouseEvent *e) {
    if(e->isEndEvent()) {

        // build new pieces from new subdivisions
        for(auto piece: m_currentAction.subdivisionPolys) {
            qDebug() << "adding piece";
            addPiece(piece);
        }

        for(auto piece: m_currentAction.removals) {
            qDebug() << "removing piece";
            m_currentAction.removalPolys << piece->polygon();
            scene()->removeItem(piece);
            m_pieces.removeAll(piece);
        }

        resetPreview();

        m_drawing = false;

        m_actions.push_front(m_currentAction);
        m_currentAction.clear();
    }
}

void PatternGraphicsView::undo() {
    if(m_actions.isEmpty()) return;

    isSetup = true;
    DrawingAction last = m_actions.takeFirst();

    for(auto subdivision: last.subdivisions) {
        if(subdivision->scene() == scene())
            scene()->removeItem(subdivision);
        m_pieces.removeAll(subdivision);
    }

    for(auto removed: last.removalPolys) {
        addPiece(removed);
    }
    isSetup = false;
}

// used to continue drawing the guide line until it terminates against another line
void PatternGraphicsView::extendToBounds(QLineF &line, QList<QPolygonF> &subdivisions, QList<QGraphicsPolygonItem *> &removals) {
    QLineF drawLine = QLineF(line);
    qreal min_p1_distance = std::numeric_limits<qreal>::max();
    qreal min_p2_distance = std::numeric_limits<qreal>::max();
    QPolygonF parentPoly;
    QList<QPolygonF> intersectedPolys;

    // do bounded check on our line extended by the max length within parent shape
    qreal length = qSqrt((scene()->sceneRect().width() * scene()->sceneRect().height()));
    auto compLine = extendLine(line, length, length);

    QList<QPointF> bisection;

    for (QGraphicsPolygonItem *piece: m_pieces) {
        auto poly = piece->polygon();
        auto rect = piece->boundingRect();

        bool parentPiece = false;

        // only check squares we've entered with our cursor
        if(piece->contains(m_anchorPoint)) {
            parentPiece = true;
            qDebug() << "got parent piece";
        } else if(poly.intersects(QPolygonF() << drawLine.p1() << drawLine.p2())) {
            parentPiece = false;
            qDebug() << " got intersected piece";
        } else {
            continue;
        }

        qDebug() << "resetting minimum";
        min_p1_distance = std::numeric_limits<qreal>::max();
        min_p2_distance = std::numeric_limits<qreal>::max();

        removals << piece;

        QPolygonF subA;
        QPolygonF subB;
        QPolygonF *current = &subA;

        for(int i = 0; i < poly.size(); ++i) {
            *current << poly[i];
            int nextIndex = i+1;
            nextIndex = nextIndex < poly.size() ? nextIndex : 0;

            auto polyLine = QLineF(poly[i], poly[nextIndex]);
            QPointF point;

            if(compLine.intersects(polyLine, &point) == QLineF::BoundedIntersection) {
                bisection << point;
                // save points for polygons
                *current << point;
                current = (current == &subA) ? &subB : &subA;
                *current << point;
            }
        }

        subdivisions << subA << subB;

    }

    if(bisection.empty())
        return;

    // from set of points of subdivision, get line
    std::sort(bisection.begin(), bisection.end(),
        [](const QPointF &a, const QPointF &b) {
            if (a.x() != b.x()) {
                return a.x() < b.x(); // Sort by X
            }
            return a.y() < b.y();     // Tie-breaker: sort by Y
        });

    line.setP1(bisection.first());
    line.setP2(bisection.last());
}

void PatternGraphicsView::leaveEvent(QEvent *e) {
    QGraphicsView::leaveEvent(e);

    if(!m_drawing) {
        m_previewLine->setPen(Qt::NoPen);
        m_previewGuide->setPen(Qt::NoPen);
        m_previewStartPoint->setPen(Qt::NoPen);
        m_previewStartPoint->setBrush(Qt::NoBrush);
        m_previewEndPoint->setPen(Qt::NoPen);
        m_previewEndPoint->setBrush(Qt::NoBrush);
    }

}

