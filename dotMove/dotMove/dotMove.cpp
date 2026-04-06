#include "dotMove.hpp"
using namespace NXOpen;
using namespace NXOpen::BlockStyler;

Session *(dotMove::theSession) = NULL;
UI *(dotMove::theUI) = NULL;

dotMove::dotMove()
{
    try
    {
        // Initialize the NX Open C++ API environment
        dotMove::theSession = NXOpen::Session::GetSession();
        dotMove::theUI = UI::GetUI();
        theDlxFileName = "dotMove.dlx";
        theDialog = dotMove::theUI->CreateDialog(theDlxFileName);
        // Registration of callback functions
        theDialog->AddApplyHandler(make_callback(this, &dotMove::apply_cb));
        theDialog->AddOkHandler(make_callback(this, &dotMove::ok_cb));
        theDialog->AddUpdateHandler(make_callback(this, &dotMove::update_cb));
        theDialog->AddInitializeHandler(make_callback(this, &dotMove::initialize_cb));
        theDialog->AddDialogShownHandler(make_callback(this, &dotMove::dialogShown_cb));
    }
    catch(exception& ex)
    {
        //---- Enter your exception handling code here -----
        throw;
    }
}

dotMove::~dotMove()
{
    if (theDialog != NULL)
    {
        delete theDialog;
        theDialog = NULL;
    }
}

extern "C" DllExport void  ufusr(char *param, int *retcod, int param_len)
{
    dotMove *thedotMove = NULL;
    try
    {
        thedotMove = new dotMove();
        // The following method shows the dialog immediately
        thedotMove->Launch();
    }
    catch(exception& ex)
    {
        //---- Enter your exception handling code here -----
        dotMove::theUI->NXMessageBox()->Show("Block Styler", NXOpen::NXMessageBox::DialogTypeError, ex.what());
    }
    if(thedotMove != NULL)
    {
        delete thedotMove;
        thedotMove = NULL;
    }
}

extern "C" DllExport int ufusr_ask_unload()
{
    //return (int)Session::LibraryUnloadOptionExplicitly;
    return (int)Session::LibraryUnloadOptionImmediately;
    //return (int)Session::LibraryUnloadOptionAtTermination;
}

extern "C" DllExport void ufusr_cleanup(void)
{
    try
    {
        //---- Enter your callback code here -----
    }
    catch(exception& ex)
    {
        //---- Enter your exception handling code here -----
        dotMove::theUI->NXMessageBox()->Show("Block Styler", NXOpen::NXMessageBox::DialogTypeError, ex.what());
    }
}

NXOpen::BlockStyler::BlockDialog::DialogResponse dotMove::Launch()
{
    NXOpen::BlockStyler::BlockDialog::DialogResponse dialogResponse= NXOpen::BlockStyler::BlockDialog::DialogResponse::DialogResponseInvalid;
    try
    {
        dialogResponse=theDialog->Launch();
    }
    catch(exception& ex)
    {
        //---- Enter your exception handling code here -----
        dotMove::theUI->NXMessageBox()->Show("Block Styler", NXOpen::NXMessageBox::DialogTypeError, ex.what());
    }
    return dialogResponse;
}

void dotMove::initialize_cb()
{
    try
    {
        methodGroup = dynamic_cast<NXOpen::BlockStyler::Group*>(theDialog->TopBlock()->FindBlock("methodGroup"));
        moveButton = dynamic_cast<NXOpen::BlockStyler::Button*>(theDialog->TopBlock()->FindBlock("moveButton"));
        copyButton = dynamic_cast<NXOpen::BlockStyler::Button*>(theDialog->TopBlock()->FindBlock("copyButton"));
        objSeclectGroup = dynamic_cast<NXOpen::BlockStyler::Group*>(theDialog->TopBlock()->FindBlock("objSeclectGroup"));
        selectObject = dynamic_cast<NXOpen::BlockStyler::SelectObject*>(theDialog->TopBlock()->FindBlock("selectObject"));
        group = dynamic_cast<NXOpen::BlockStyler::Group*>(theDialog->TopBlock()->FindBlock("group"));
        startpoint = dynamic_cast<NXOpen::BlockStyler::SpecifyPoint*>(theDialog->TopBlock()->FindBlock("startpoint"));
        startpointenum = dynamic_cast<NXOpen::BlockStyler::Enumeration*>(theDialog->TopBlock()->FindBlock("startpointenum"));
        group1 = dynamic_cast<NXOpen::BlockStyler::Group*>(theDialog->TopBlock()->FindBlock("group1"));
        finishpoint = dynamic_cast<NXOpen::BlockStyler::SpecifyPoint*>(theDialog->TopBlock()->FindBlock("finishpoint"));
        finishpointenum = dynamic_cast<NXOpen::BlockStyler::Enumeration*>(theDialog->TopBlock()->FindBlock("finishpointenum"));
    }
    catch(exception& ex)
    {
        //---- Enter your exception handling code here -----
        dotMove::theUI->NXMessageBox()->Show("Block Styler", NXOpen::NXMessageBox::DialogTypeError, ex.what());
    }
}

void dotMove::dialogShown_cb()
{
    try
    {
        //---- Enter your callback code here -----
    }
    catch(exception& ex)
    {
        //---- Enter your exception handling code here -----
        dotMove::theUI->NXMessageBox()->Show("Block Styler", NXOpen::NXMessageBox::DialogTypeError, ex.what());
    }
}

int dotMove::apply_cb()
{
    int errorCode = 0;
    try
    {
        //---- Enter your callback code here -----
    }
    catch(exception& ex)
    {
        //---- Enter your exception handling code here -----
        errorCode = 1;
        dotMove::theUI->NXMessageBox()->Show("Block Styler", NXOpen::NXMessageBox::DialogTypeError, ex.what());
    }
    return errorCode;
}

int dotMove::update_cb(NXOpen::BlockStyler::UIBlock* block)
{
    try
    {
        if (block == moveButton) {
            ExecuteMove();
        }
        else if (block == copyButton) {
            ExecuteCopy();
        }
    }
    catch (exception& ex)
    {
        dotMove::theUI->NXMessageBox()->Show("Block Styler", NXOpen::NXMessageBox::DialogTypeError, ex.what());
    }
    return 0;
}

int dotMove::ok_cb()
{
    int errorCode = 0;
    try
    {
        errorCode = apply_cb();
    }
    catch(exception& ex)
    {
        //---- Enter your exception handling code here -----
        errorCode = 1;
        dotMove::theUI->NXMessageBox()->Show("Block Styler", NXOpen::NXMessageBox::DialogTypeError, ex.what());
    }
    return errorCode;
}

std::vector<NXOpen::NXObject*> dotMove::GetSelectedObjects() {
    std::vector<NXOpen::NXObject*> selectedObjs;
    if (selectObject == nullptr) return selectedObjs;
    std::vector<NXOpen::TaggedObject*> taggedObjs = selectObject->GetSelectedObjects();
    for (auto obj : taggedObjs) {
        NXOpen::NXObject* nxObj = dynamic_cast<NXOpen::NXObject*>(obj);
        if (nxObj != nullptr) selectedObjs.push_back(nxObj);
    }
    return selectedObjs;
}

NXOpen::Point3d dotMove::GetStartPoint() {
    if (startpoint == nullptr) {
        return { 0.0, 0.0, 0.0 };
    }
    return startpoint->Point();
}

NXOpen::Point3d dotMove::GetFinishPoint() {
    if (finishpoint == nullptr) {
        return { 0.0, 0.0, 0.0 };
    }
    return finishpoint->Point();
}

bool dotMove::ValidateParameters() {
    if (GetSelectedObjects().empty()) {
        theUI->NXMessageBox()->Show("提示", NXOpen::NXMessageBox::DialogTypeInformation, "请先选择要操作的对象！");
        return false;
    }
    return true;
}

void dotMove::ExecuteMove() { ExecutePointToPointLogic(false); }
void dotMove::ExecuteCopy() { ExecutePointToPointLogic(true); }

void dotMove::ExecutePointToPointLogic(bool isCopy) {

    if (!ValidateParameters()) return;

    NXOpen::Session* theSession = NXOpen::Session::GetSession();
    NXOpen::Part* workPart = theSession->Parts()->Work();
    NXString markName = isCopy ? "Point-to-Point Copy" : "Point-to-Point Move";
    NXOpen::Session::UndoMarkId markId = theSession->SetUndoMark(NXOpen::Session::MarkVisibilityVisible, markName);

    NXOpen::Features::MoveObjectBuilder* moveBuilder = nullptr;
    NXOpen::Point* ptStart = nullptr;
    NXOpen::Point* ptEnd = nullptr;

    try {
        moveBuilder = workPart->BaseFeatures()->CreateMoveObjectBuilder(nullptr);
        auto resMode = isCopy ?
            NXOpen::Features::MoveObjectBuilder::MoveObjectResultOptionsCopyOriginal :
            NXOpen::Features::MoveObjectBuilder::MoveObjectResultOptionsMoveOriginal;
        moveBuilder->SetMoveObjectResult(resMode);
        moveBuilder->ObjectToMoveObject()->Add(GetSelectedObjects());
        NXOpen::GeometricUtilities::ModlMotion* motion = moveBuilder->TransformMotion();
        motion->SetOption(NXOpen::GeometricUtilities::ModlMotion::OptionsPointToPoint);
        NXOpen::Point3d p1 = GetStartPoint();
        NXOpen::Point3d p2 = GetFinishPoint();
        ptStart = workPart->Points()->CreatePoint(p1);
        ptEnd = workPart->Points()->CreatePoint(p2);
        motion->SetFromPoint(ptStart);
		motion->SetToPoint(ptEnd);
        moveBuilder->Commit();
        moveBuilder->Destroy();
        moveBuilder = nullptr;
        if (ptStart != nullptr) {
            theSession->UpdateManager()->AddToDeleteList(ptStart);
        }
        if (ptEnd != nullptr) {
            theSession->UpdateManager()->AddToDeleteList(ptEnd);
        }
        theSession->UpdateManager()->DoUpdate(markId);
    }
    catch (const NXOpen::NXException& ex) {
        theSession->UndoToMark(markId, NULL);
        dotMove::theUI->NXMessageBox()->Show("Error", NXOpen::NXMessageBox::DialogTypeError, ex.Message());
    }
    if (moveBuilder != nullptr) moveBuilder->Destroy();
}

PropertyList* dotMove::GetBlockProperties(const char *blockID)
{
    return theDialog->GetBlockProperties(blockID);
}
