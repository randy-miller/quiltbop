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

    // finding new line, borders
    m_borderPieces.clear();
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
                m_borderPieces << piece;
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
    m_borderLine = coveredLines[0];
    m_highlightedLine->setLine(m_borderLine);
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
        if(!m_clearing && !highlightLineUnderCursor()) {
            m_highlightedLine->setLine(QLineF());
            m_highlightedLine->setPen(Qt::NoPen);
        }
    }

    // qDebug() << "got event [" << e->pos().rx() << "," << e->pos().ry() << "]";
}

void PatternGraphicsView::mousePressEvent(QMouseEvent *e) {
    if(e->isBeginEvent() && !m_drawing && !m_clearing) {
        auto button = e->button();
        if(button == Qt::MouseButton::LeftButton) {
            m_drawing = true;
            m_anchorPoint = e->position();
        } else {
            m_clearing = true;
            deleteHighlightedLine();
        }
    }
}

void PatternGraphicsView::deleteHighlightedLine() {
    QPainterPath combinedPath;

    // Combine the path of each neighbor square
    // then remove from scene
    qDebug() << "border pieces are " << m_borderPieces.size();
    if(!(m_borderPieces.size() == 2)) return;

    qDebug() << "deleting line";

    auto leftPiece = m_borderPieces[0];
    auto rightPiece = m_borderPieces[1];

    auto leftPoly = leftPiece->polygon();
    auto rightPoly = rightPiece->polygon();

    auto p1 = m_highlightedLine->line().p1();
    auto p2 = m_highlightedLine->line().p2();

    int leftP1, leftP2, rightP1, rightP2;

    // get index of p1 and p2 in left piece
    for(int i = 0; i < leftPoly.size(); ++i) {
        auto p = leftPoly[i];
        if(qFuzzyCompare(p, p1)) {
            leftP1 = i;
        }
        if(qFuzzyCompare(p, p2)) {
            leftP2 = i;
        }
    }

    // and in right piece
    for(int i = 0; i < rightPoly.size(); ++i) {
        auto p = rightPoly[i];
        if(qFuzzyCompare(p, p1)) {
            rightP1 = i;
        }
        if(qFuzzyCompare(p, p2)) {
            rightP2 = i;
        }
    }

    qDebug() << "leftp1: " << leftP1 << ", leftp2: " << leftP2 << ", rightp1: " << rightP1 << ", rightp2: " << rightP2;

    // do the piece's points follow the same order as the line
    //       p1 -> p2
    // p1 -> p2 -> p3 -> p4
    //  or oppose it
    //       p2 <- p1
    // p1 -> p2 -> p3 -> p4

    bool leftWrap = qAbs(leftP2 - leftP1) != 1;
    bool rightWrap = qAbs(rightP2 - rightP1) != 1;

    bool leftLinewise = leftWrap ? leftP1 != 0 : leftP1 < leftP2;
    bool rightLinewise = rightWrap? rightP1 != 0 : rightP1 < rightP2;

    // since line is between pieces, two polygons defined clockwise
    // will have opposite linewise orientations
    // l2 -> l3  p1  r2 -> r3
    // ^     |   |   ^     |
    // |     v   v   |     v
    // l1 <- l4  p2  r1 <- r4
    //
    // new shape should look like
    //
    // l2 -> r3
    // ^     |
    // |     v
    // l1 <- r4
    // algorithm assumes matching polygon orientations
    // and opposite linewise orientations

    // if not same orientation, reverse right poly
    // and update indices
    if(leftLinewise == rightLinewise) {
        qDebug() << "reversing right poly";
        std::reverse(rightPoly.begin(), rightPoly.end());
        int end_index = rightPoly.size() - 1;
        rightP1 = end_index - rightP1;
        rightP2 = end_index - rightP2;
    }

    QPolygonF newPoly;

    // keep joint points to test for convexity
    QPolygonF newPolyConvexTest;

    // add all left polygon points before the line
    // then add all right polygon points after the line
    // then add all right polygon points before the line
    // then add all left polygon points adfter the line
    qDebug() << "creating new polygon linewise ? " << (leftLinewise ? "true" : "false");
    for(int i = 0; i < leftPoly.size(); ++i) {
        if(i < (leftLinewise ? leftP1 : leftP2) || i > (leftLinewise ? leftP2 : leftP1)) {
            newPoly << leftPoly[i];
            newPolyConvexTest << leftPoly[i];
            qDebug() << "adding leftPoly[" << i << "]";
        }

        if(i == (leftLinewise ? leftP1 : leftP2)) {
            newPolyConvexTest << leftPoly[i];
            for(int j = (leftLinewise ? rightP1 : rightP2) + 1;
                 j < (rightWrap ? rightPoly.size() - 1 : rightPoly.size());
                 ++j) {
                qDebug() << "adding rightPoly[" << j << "]";
                newPoly << rightPoly[j];
                newPolyConvexTest << rightPoly[j];
            }
            if(!rightWrap) {
                for(int j = 0; j < (leftLinewise ? rightP2 : rightP1); ++j) {
                    qDebug() << "adding rightPoly[" << j << "]";
                    newPoly << rightPoly[j];
                    newPolyConvexTest << rightPoly[j];
                }
            }
        }

        if(i == (leftLinewise ? leftP2 : leftP1)) {
            newPolyConvexTest << leftPoly[i];
        }
    }

    // verify resulting shape is convex by
    // verifying every corner is consistently > or < 180 degrees
    bool firstAngle = true;
    bool obtuse = false;
    bool convex = true;
    for(int i = 0; i < newPolyConvexTest.size(); ++i) {
        auto p1 = newPolyConvexTest[i];
        int next_1 = i + 1 < newPolyConvexTest.size() ? i + 1 : 0;
        int next_2 = next_1 + 1 < newPolyConvexTest.size() ? next_1 + 1 : 0;
        auto p2 = newPolyConvexTest[next_1];
        auto p3 = newPolyConvexTest[next_2];

        int angle = QLineF(p1, p2).angleTo(QLineF(p2, p3));
        qDebug() << "got angle " << angle;

        if(angle == 0 || angle == 180) continue;
        if(firstAngle) {
            obtuse = angle > 180;
            firstAngle = false;
        } else {
            if(angle > 180) {
                if(!obtuse) {
                    convex = false;
                }
            } else if(angle < 180) {
                if(obtuse) {
                    convex = false;
                }
            }
        }
    }

    // delete highlighted line
    m_highlightedLine->setLine(QLineF());
    m_highlightedLine->setPen(Qt::NoPen);

    if(!convex) {
        qDebug() << "resulting shape is convex and invalid";
        return;
    }

    leftPiece->setPolygon(newPoly);

    m_pieces.removeAll(rightPiece);
    scene()->removeItem(rightPiece);

    m_borderPieces.clear();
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

        auto button = e->button();
        if(button == Qt::MouseButton::LeftButton) {
            // build new pieces from new subdivisions
            for(auto piece: m_currentAction.subdivisionPolys) {
                qDebug() << "adding piece";
                addPiece(piece);
            }

            for(auto piece: m_currentAction.removals) {
                qDebug() << "removing piece";
                m_currentAction.removalPolys << piece->polygon();
                m_pieces.removeAll(piece);
                scene()->removeItem(piece);
            }

            resetPreview();

            m_actions.push_front(m_currentAction);
            m_currentAction.clear();

            m_drawing = false;
        } else {
            m_clearing = false;
        }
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

