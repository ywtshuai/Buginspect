/*
   SA
   ----------------------------------------------

   Written and maintained by Cheng Wen (<wcventure@outlook.com>), Xidian University (Guangzhou)
*/
#define SA_LLVM_PASS
#include "config.h"
#include "debug.h"

// system header
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <set>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <algorithm>
#include <cassert>
#include <sys/resource.h>  // increase stack size

// LLVM header

#include <llvm/Pass.h>
#include "llvm/ADT/PostOrderIterator.h"
#include "llvm/ADT/SCCIterator.h"
#include <llvm/ADT/Statistic.h>
#include <llvm/ADT/STLExtras.h>
#include <llvm/ADT/SmallVector.h>
#include <llvm/IR/CFG.h>
#include <llvm/IR/Type.h>
#include <llvm/IR/User.h>
#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/IRBuilder.h>
#include <llvm/IR/Module.h>          // for Module
#include <llvm/IR/Function.h>        // for Function
#include <llvm/IR/BasicBlock.h>      // for BasicBlock
#include <llvm/IR/Instructions.h>    // for Instructions
#include <llvm/IR/GlobalVariable.h>  // for GlobalVariable
#include <llvm/IR/InstrTypes.h>      // for TerminatorInst
#include <llvm/IR/IntrinsicInst.h>   // for intrinsic instruction
#include <llvm/IR/InstIterator.h>    // for inst iteration
#include <llvm/IR/Constant.h>
#include <llvm/IR/Dominators.h>
#include <llvm/Support/CommandLine.h>
#include <llvm/Support/Debug.h>
#include <llvm/Support/Compiler.h>
#include <llvm/Support/MemoryBuffer.h>
#include <llvm/Support/raw_ostream.h>
#include <llvm/Transforms/IPO/PassManagerBuilder.h>
#include <llvm/Transforms/Utils/Local.h>  // for FindDbgAddrUses
#include <llvm/Transforms/Utils/ValueMapper.h>
#include <llvm/Transforms/Utils/Cloning.h>
#include <llvm/Analysis/PostDominators.h>
#include <llvm/Analysis/CallGraph.h>
#include <llvm/Analysis/CFG.h>            // for CFG
#include <llvm/Analysis/LoopInfo.h>
#if LLVM_VERSION_MAJOR >= 4
#include <llvm/Demangle/Demangle.h>
#endif

// 3rd
#include "PointerAnalysis.h"
#include <boost/algorithm/string.hpp>

#if LLVM_VERSION_MAJOR >= 13  // 11			/* use new pass manager */
#include "llvm/Passes/PassPlugin.h"
#include "llvm/Passes/PassBuilder.h"
#include "llvm/IR/PassManager.h"
#else
#include "llvm/IR/LegacyPassManager.h"
#include "llvm/Passes/PassBuilder.h"
#include "llvm/Transforms/IPO/PassManagerBuilder.h"
#endif

#if LLVM_VERSION_MAJOR >= 14 /* how about stable interfaces? */
#include "llvm/Passes/OptimizationLevel.h"
#endif

#if LLVM_VERSION_MAJOR >= 4 || (LLVM_VERSION_MAJOR == 3 && LLVM_VERSION_MINOR > 4)
#include "llvm/IR/DebugInfo.h"
#include "llvm/IR/CFG.h"
#else
#include "llvm/DebugInfo.h"
#include "llvm/Support/CFG.h"
#endif

using namespace llvm;
using namespace std::chrono;
using namespace std;
using std::cout;
using std::endl;
using std::vector;


std::string cxxfilt(const char* functionName) {
	
	char result_buf[100];
	char* cc_vcommand = "c++filt ";
	unsigned int len_vcommand = strlen(functionName)+strlen(cc_vcommand);
	char* cc_version = (char*)malloc(sizeof(char*)*len_vcommand);
	memset(cc_version, 0, sizeof(len_vcommand));
	strcat(cc_version, cc_vcommand);
	strcat(cc_version, functionName);
 	
	FILE *fp;
	int rc = 0; // 用于接收命令返回值
	fp = popen(cc_version, "r");
	if(NULL == fp) {
		printf("fail to execute popen.");
		exit(1);
	}
	while(fgets(result_buf, sizeof(result_buf), fp) != NULL) {
		//为了下面输出好看些，把命令返回的换行符去掉
		if('\n' == result_buf[strlen(result_buf)-1]) {
			result_buf[strlen(result_buf)-1] = '\0';
		}
	}
	//printf("command:[%s]; output: [%s]\r\n", cc_version, result_buf);
	
	rc = pclose(fp); // 等待命令执行完毕并关闭管道及文件指针
	if(-1 == rc) {
		perror("fail to execute pclose.");
		exit(1);
	}

	std::string str(result_buf);
	return str;
}


namespace {
#if LLVM_VERSION_MAJOR >= 13  // 11			/* use new pass manager */
class CallGraphPass : public PassInfoMixin<CallGraphPass> {
public:
    CallGraphPass()
    {}
#else
struct CallGraphPass : public ModulePass {
public:
    static char ID; // Pass ID, replacement for typeid

    Graph *callgraph = new Graph();
    PointerAnalysis *pointerAnalysis = new PointerAnalysis();

    CallGraphPass() : ModulePass(ID) {}

    virtual void getAnalysisUsage(AnalysisUsage &AU) const override {
        AU.addRequiredTransitive<CallGraphWrapperPass>();
        AU.setPreservesAll();
    }
#endif

#if LLVM_VERSION_MAJOR >= 13  // 11			/* use new pass manager */
    PreservedAnalyses run(llvm::Module &M, ModuleAnalysisManager &MAM);
#else
    virtual bool runOnModule(llvm::Module &M) override;
#endif

#if LLVM_VERSION_MAJOR <= 3
    const char *getPassName() const override
    {
        return "CallGraphPass Instrumentation";
    }
#elif LLVM_VERSION_MAJOR >= 4 && LLVM_VERSION_MAJOR <= 12
    StringRef getPassName() const override
    {
        return "CallGraphPass Instrumentation";
    }
#endif 

    virtual bool doFinalization(llvm::Module &M) override {
        //pointerAnalysis->printPointToSet();
        //pointerAnalysis->processWorkList(callgraph); // resolve Pointers and modify the callgraph
        //callgraph->printGraph();

        //Clean up 
        delete callgraph;
        delete pointerAnalysis;
        return true;
    }

};
} // namespace


#if LLVM_VERSION_MAJOR >= 13  // 11			/* use new pass manager */
extern "C" ::llvm::PassPluginLibraryInfo LLVM_ATTRIBUTE_WEAK llvmGetPassPluginInfo()
{

    return {LLVM_PLUGIN_API_VERSION,
        "CallGraphPass",
        "v0.1",
        /* lambda to insert our pass into the pass pipeline. */
        [](PassBuilder &PB) {

#if 1
#if LLVM_VERSION_MAJOR <= 13
            using OptimizationLevel = typename PassBuilder::OptimizationLevel;
#endif
            PB.registerOptimizerLastEPCallback(
                [](ModulePassManager &MPM, OptimizationLevel OL) { MPM.addPass(CallGraphPass()); });
/* TODO LTO registration */
#else
            using PipelineElement = typename PassBuilder::PipelineElement;
            PB.registerPipelineParsingCallback([](StringRef Name, ModulePassManager &MPM, ArrayRef<PipelineElement>) {
                if (Name == "CallGraphPass") {
                    MPM.addPass(CallGraphPass());
                    return true;
                } else {
                    return false;
                }
            });
#endif
        }};
}
#else
char CallGraphPass::ID = 0;
#endif


/*!
 * Get source code line number of a function according to debug info
 */
std::string getSourceLocOfFunction(const llvm::Function *F)
{
    std::string str;
    raw_string_ostream rawstr(str);
    NamedMDNode* CU_Nodes = F->getParent()->getNamedMetadata("llvm.dbg.cu");
    if(CU_Nodes) {
      /*
       * Looks like the DICompileUnt->getSubprogram was moved into Function::
       */
        for (unsigned i = 0, e = CU_Nodes->getNumOperands(); i != e; ++i) {
		#if LLVM_VERSION_MAJOR < 4 /* LLVM 3.6.2 */
            DICompileUnit CUNode(CU_Nodes->getOperand(i));
            DIArray SPs = CUNode.getSubprograms();
            for (unsigned i = 0, e = SPs.getNumElements(); i != e; ++i) {
                DISubprogram SP(SPs.getElement(i));
                if (F == SP.getFunction()) {
                    //rawstr << "in line: " << SP.getLineNumber() << " file: " << SP.getFilename();
                    rawstr << SP.getFilename() << ":" << SP.getLineNumber();
                }
            }
        #else
            /*
            * https://reviews.llvm.org/D18074?id=50385 
            * looks like the relevant
            */
            if (DISubprogram *SP =  F->getSubprogram()) {
                if (SP->describes(F)) {
                    //rawstr << "in line: " << SP->getLine() << " file: " << SP->getFilename();
                    rawstr << SP->getFilename() << ":" << SP->getLine();
                }
            }    
        #endif
        }
    }
    return rawstr.str();
}


std::string getFunctionSourceLocFile(const Function *F)
{
    if (F == NULL)
        return "empty val";

    std::string str;
    raw_string_ostream rawstr(str);
    NamedMDNode* CU_Nodes = F->getParent()->getNamedMetadata("llvm.dbg.cu");
    if(CU_Nodes) {
      /*
       * Looks like the DICompileUnt->getSubprogram was moved into Function::
       */
        for (unsigned i = 0, e = CU_Nodes->getNumOperands(); i != e; ++i) {
		#if LLVM_VERSION_MAJOR < 4 /* LLVM 3.6.2 */
            DICompileUnit CUNode(CU_Nodes->getOperand(i));
            DIArray SPs = CUNode.getSubprograms();
            for (unsigned i = 0, e = SPs.getNumElements(); i != e; ++i) {
                DISubprogram SP(SPs.getElement(i));
                if (F == SP.getFunction()) {
                    //rawstr << "in line: " << SP.getLineNumber() << " file: " << SP.getFilename();
                    rawstr << SP.getFilename();
                }
            }
        #else
            /*
            * https://reviews.llvm.org/D18074?id=50385 
            * looks like the relevant
            */
            if (DISubprogram *SP =  F->getSubprogram()) {
                if (SP->describes(F)) {
                    //rawstr << "in line: " << SP->getLine() << " file: " << SP->getFilename();
                    rawstr << SP->getFilename();
                }
            }    
        #endif
        }
    }
    return rawstr.str();
}


unsigned int getSourceLine(const Value *val)
{
    unsigned int LineNO = 0;

    if (val == NULL)
        return LineNO;   

    if (const Instruction *inst = dyn_cast<Instruction>(val)) {
        if (isa<AllocaInst>(inst)) {
#if LLVM_VERSION_MAJOR <= 5 /* LLVM 4.0, 5.0*/
            DbgDeclareInst *DDI = llvm::FindAllocaDbgDeclare(const_cast<Instruction *>(inst));
            if (DDI) {
                DIVariable *DIVar = cast<DIVariable>(DDI->getVariable());
#if LLVM_VERSION_MAJOR <= 3
                LineNO =  DIVar->getLineNumber();
#else
                LineNO = DIVar->getLine();
#endif
            }
#else /* LLVM 6.0+ , LLVM 12.0 */
            for (DbgInfoIntrinsic *DII : FindDbgAddrUses(const_cast<Instruction *>(inst))) {
                if (DbgDeclareInst *DDI = dyn_cast<DbgDeclareInst>(DII)) {
                    DIVariable *DIVar = cast<DIVariable>(DDI->getVariable());
                    LineNO = DIVar->getLine();
                    break;
                }
            }
#endif
        } else if (MDNode *N = inst->getMetadata("dbg")) {  // Here I is an LLVM instruction
#if LLVM_VERSION_MAJOR <= 3
            DILocation Loc(N);
            unsigned tmpLine = Loc.getLineNumber();
            StringRef File = Loc.getFilename();
#else
            DILocation *Loc = cast<DILocation>(N);  // DILocation is in DebugInfo.h
            unsigned tmpLine = Loc->getLine();
            StringRef File = Loc->getFilename();
#endif
            LineNO = tmpLine;
        }
    }
    else {
        LineNO = 0;
    }
    return LineNO;
}


std::string getFunctionSourceLocStart(const Function *F)
{
    if (F == NULL)
        return "empty val";

    std::string str;
    raw_string_ostream rawstr(str);
    NamedMDNode* CU_Nodes = F->getParent()->getNamedMetadata("llvm.dbg.cu");
    if(CU_Nodes) {
      /*
       * Looks like the DICompileUnt->getSubprogram was moved into Function::
       */
        for (unsigned i = 0, e = CU_Nodes->getNumOperands(); i != e; ++i) {
		#if LLVM_VERSION_MAJOR < 4 /* LLVM 3.6.2 */
            DICompileUnit CUNode(CU_Nodes->getOperand(i));
            DIArray SPs = CUNode.getSubprograms();
            for (unsigned i = 0, e = SPs.getNumElements(); i != e; ++i) {
                DISubprogram SP(SPs.getElement(i));
                if (F == SP.getFunction()) {
                    //rawstr << "in line: " << SP.getLineNumber() << " file: " << SP.getFilename();
                    rawstr << SP.getLineNumber();
                }
            }
        #else
            /*
            * https://reviews.llvm.org/D18074?id=50385 
            * looks like the relevant
            */
            if (DISubprogram *SP =  F->getSubprogram()) {
                if (SP->describes(F)) {
                    //rawstr << "in line: " << SP->getLine() << " file: " << SP->getFilename();
                    rawstr << SP->getLine();
                }
            }    
        #endif
        }
    }
    return rawstr.str();
}


std::string getFunctionSourceLocEnd(Function *F)
{
    if (F == NULL)
        return "empty val";

    std::string fnFile;
    std::string str;
    raw_string_ostream rawstr(str);

    NamedMDNode* CU_Nodes = F->getParent()->getNamedMetadata("llvm.dbg.cu");
    if(CU_Nodes) {
      /*
       * Looks like the DICompileUnt->getSubprogram was moved into Function::
       */
        for (unsigned i = 0, e = CU_Nodes->getNumOperands(); i != e; ++i) {
		#if LLVM_VERSION_MAJOR < 4 /* LLVM 3.6.2 */
            DICompileUnit CUNode(CU_Nodes->getOperand(i));
            DIArray SPs = CUNode.getSubprograms();
            for (unsigned i = 0, e = SPs.getNumElements(); i != e; ++i) {
                DISubprogram SP(SPs.getElement(i));
                if (F == SP.getFunction()) {
                    fnFile = SP->getFilename().str();
                }
            }
        #else
            /*
            * https://reviews.llvm.org/D18074?id=50385 
            * looks like the relevant
            */
            if (DISubprogram *SP =  F->getSubprogram()) {
                if (SP->describes(F)) {
                    fnFile = SP->getFilename().str();
                }
            }    
        #endif
        }
    }
    
    // Traverse this function
    unsigned int EndLineNO = 0;
    for(Function::iterator basicblock = F->begin(), BEnd = F->end(); basicblock != BEnd; basicblock++) { //遍历每一条指令
        if (Instruction *inst = basicblock->getTerminator()) {
            unsigned int CurLineNO = getSourceLine(inst);
            if (CurLineNO > EndLineNO) {
                EndLineNO = CurLineNO;
            }
            continue;
        } else {
            for(BasicBlock::iterator instruction = basicblock->begin(), IEnd = basicblock->end(); instruction!=IEnd; instruction++) { //遍历每一条指令
                if(Instruction *inst = dyn_cast<Instruction>(instruction)) {		
                    unsigned int CurLineNO = getSourceLine(inst);
                    if (CurLineNO > EndLineNO) {
                        EndLineNO = CurLineNO;
                    }
                }
            }
        }
    }

    rawstr << EndLineNO + 1;
    return rawstr.str();
}


std::string getFunctionDirectory(const Function *F)
{
    if (F == NULL)
        return "empty val";

    std::string str;
    raw_string_ostream rawstr(str);
    NamedMDNode* CU_Nodes = F->getParent()->getNamedMetadata("llvm.dbg.cu");
    if(CU_Nodes) {
      /*
       * Looks like the DICompileUnt->getSubprogram was moved into Function::
       */
        for (unsigned i = 0, e = CU_Nodes->getNumOperands(); i != e; ++i) {
		#if LLVM_VERSION_MAJOR < 4 /* LLVM 3.6.2 */
            DICompileUnit CUNode(CU_Nodes->getOperand(i));
            DIArray SPs = CUNode.getSubprograms();
            for (unsigned i = 0, e = SPs.getNumElements(); i != e; ++i) {
                DISubprogram SP(SPs.getElement(i));
                if (F == SP.getFunction()) {
                    rawstr << SP->getDirectory();
                }
            }
        #else
            /*
            * https://reviews.llvm.org/D18074?id=50385 
            * looks like the relevant
            */
            if (DISubprogram *SP =  F->getSubprogram()) {
                if (SP->describes(F)) {
                    rawstr << SP->getDirectory();
                }
            }    
        #endif
        }
    }
    return rawstr.str();
}


/*!
 * Get the meta data (line number and file name) info of a LLVM value
 */
std::string getSourceLoc(const Value *val)
{
    if (val == NULL)
        return "empty val";

    std::string str;
    raw_string_ostream rawstr(str);
    if (const Instruction *inst = dyn_cast<Instruction>(val)) {
        if (isa<AllocaInst>(inst)) {
#if LLVM_VERSION_MAJOR <= 5 /* LLVM 4.0, 5.0*/
            DbgDeclareInst *DDI = llvm::FindAllocaDbgDeclare(const_cast<Instruction *>(inst));
            if (DDI) {
                DIVariable *DIVar = cast<DIVariable>(DDI->getVariable());
#if LLVM_VERSION_MAJOR <= 3
                rawstr << DIVar->getLineNumber();
#else
                rawstr << DIVar->getLine();
#endif
            }
#else /* LLVM 6.0+ , LLVM 12.0 */
            for (DbgInfoIntrinsic *DII : FindDbgAddrUses(const_cast<Instruction *>(inst))) {
                if (DbgDeclareInst *DDI = dyn_cast<DbgDeclareInst>(DII)) {
                    DIVariable *DIVar = cast<DIVariable>(DDI->getVariable());
                    rawstr << DIVar->getLine();
                    break;
                }
            }
#endif
        } else if (MDNode *N = inst->getMetadata("dbg")) {  // Here I is an LLVM instruction
#if LLVM_VERSION_MAJOR <= 3
            DILocation Loc(N);
            unsigned Line = Loc.getLineNumber();
            StringRef File = Loc.getFilename();
#else
            DILocation *Loc = cast<DILocation>(N);  // DILocation is in DebugInfo.h
            unsigned Line = Loc->getLine();
            StringRef File = Loc->getFilename();
#endif
            rawstr << File << ":" << Line;
        }
    } else if (const Argument* argument = dyn_cast<Argument>(val)) {
        if (argument->getArgNo()%10 == 1)
            rawstr << argument->getArgNo() << "st";
        else if (argument->getArgNo()%10 == 2)
            rawstr << argument->getArgNo() << "nd";
        else if (argument->getArgNo()%10 == 3)
            rawstr << argument->getArgNo() << "rd";
        else
            rawstr << argument->getArgNo() << "th";
        rawstr << " arg " << argument->getParent()->getName() << " "
               << getSourceLocOfFunction(argument->getParent());
    }
    else if (const GlobalVariable* gvar = dyn_cast<GlobalVariable>(val)) {
        rawstr << "Glob ";
        NamedMDNode* CU_Nodes = gvar->getParent()->getNamedMetadata("llvm.dbg.cu");
        if(CU_Nodes) {
            for (unsigned i = 0, e = CU_Nodes->getNumOperands(); i != e; ++i) {
			#if LLVM_VERSION_MAJOR < 4 /* LLVM 3.6.2 */
                DICompileUnit CUNode(CU_Nodes->getOperand(i));
                DIArray GVs = CUNode.getGlobalVariables();
                for (unsigned i = 0, e = GVs.getNumElements(); i != e; ++i) {
                    DIGlobalVariable GV(GVs.getElement(i));
                }
            #else
                DICompileUnit *CUNode = cast<DICompileUnit>(CU_Nodes->getOperand(i));
                for (DIGlobalVariableExpression *GV : CUNode->getGlobalVariables()) {
                    DIGlobalVariable * DGV = GV->getVariable();
                }
            #endif
            }
        }
    }
    else if (const Function* func = dyn_cast<Function>(val)) {
        rawstr << getSourceLocOfFunction(func);
    }
    else {
        rawstr << "Can only get source location for instruction, argument, global var or function.";
    }
    return rawstr.str();
}


llvm::Instruction *getPrevLLVMInstruction(llvm::Instruction *inst)
{
#if LLVM_VERSION_MAJOR <= 7 && LLVM_VERSION_MAJOR >= 4
    return inst->getPrevNode();
#elif LLVM_VERSION_MAJOR > 7
    return inst->getPrevNonDebugInstruction();
#else
    return NULL;  // TODO: ERR in LLVM 3.6.2
#endif
}


llvm::Instruction *getNextLLVMInstruction(llvm::Instruction *inst)
{
#if LLVM_VERSION_MAJOR <= 7
    return inst->getNextNode();
#else
    return inst->getNextNonDebugInstruction();
#endif
}


// wcventure: the start of sa-llvm-pass
// -------------------------------------------------------------------------------------- Main Functions
#if LLVM_VERSION_MAJOR >= 13  // 11			/* use new pass manager */
PreservedAnalyses CallGraphPass::run(llvm::Module &M, ModuleAnalysisManager &MAM)
{
#else
bool CallGraphPass::runOnModule(llvm::Module &M)
{
#endif
#if LLVM_VERSION_MAJOR >= 13  // 11		/* use new pass manager */
    auto PA = PreservedAnalyses::all();
#endif

    // Build Call Graph
    for (Function &Func : M) {

        callgraph->addNode(&Func);

        for (BasicBlock &BB : Func) {
            for (Instruction &Ins : BB) {

                if (isa<StoreInst>(Ins)) {
                    StoreInst *storeInst = dyn_cast<StoreInst>(&Ins);

                    Value *to = storeInst->getValueOperand()->stripPointerCasts();

                    Value *from = storeInst->getPointerOperand()->stripPointerCasts();
                    // Add Points-To
                    pointerAnalysis->pointsTo(from, to);
                    // Add to Worklist
                    pointerAnalysis->addToWorkList(&Ins);
                    continue;
                }
                if (isa<LoadInst>(Ins)) {
                    LoadInst *loadInst = dyn_cast<LoadInst>(&Ins);

                    Value *to = loadInst->getPointerOperand()->stripPointerCasts();
                    Value *from = dyn_cast<Value>(loadInst);

                    // Add Points-To
                    pointerAnalysis->pointsTo(from, to);
                    // Add to Worklist
                    pointerAnalysis->addToWorkList(&Ins);
                    continue;
                }

                else if (isa<CallBase>(Ins)) {
                    CallBase *callBase = dyn_cast<CallBase>(&Ins);

                    if (!callBase) {
                      // Maybe Indirect Call
                      pointerAnalysis->addToWorkList(&Ins);
                      continue;
                    }

                    // errs()<<*callInst;
                    if (callBase->isIndirectCall()) {

                      pointerAnalysis->addToWorkList(&Ins);
                      continue;
                    }

                    // Direct Call
                    Function *calleeFunc = callBase->getCalledFunction();
                    if(calleeFunc->isIntrinsic()) continue; // Ignored Function calls inserted by LLVM
                    callgraph->addNode(calleeFunc);
                    callgraph->addEdge(&Func, calleeFunc);
                }
            }
        }
    }


    // resolve Pointers and modify the callgraph
    pointerAnalysis->processWorkList(callgraph);
    callgraph->printGraph();


    // 写文件
    ofstream ofs;                       //定义流对象
    ofs.open("SaLoC.txt", ios::app);    //以追加的方式打开文件
    if(!ofs.is_open())                  //判断是否打开成功
    {
        cout << "open SaLoC.txt failed" << endl;
    #if LLVM_VERSION_MAJOR >= 13        // 11 /* use new pass manager */
        return PA;
    #else
        return true;
    #endif
    }
       
    // -------------------------------------------------------------------------

    for (llvm::Module::iterator function = M.begin(), FEnd = M.end(); function != FEnd; function++) {  // 遍历每一个Function
        if (function->isDeclaration() || function->size() == 0) {
            continue;
        }

        Function* Fptr = &*function;

        // 写入SaLoC.txt
        ofs << "["
            << "'" << Fptr->getName().str() << "', "
            << "'" << cxxfilt(Fptr->getName().str().c_str()) << "', "
            << "'" << getFunctionSourceLocFile(Fptr) << "', "
            << "'" << getFunctionSourceLocStart(Fptr) << "', "
            << "'" << getFunctionSourceLocEnd(Fptr) << "', "
            << "'" << getFunctionDirectory(Fptr) << "'"
            << "]\n";
        
        // 屏幕输出
        outs() << "["
            << "'" << Fptr->getName().str() << "', "
            << "'" << cxxfilt(Fptr->getName().str().c_str()) << "', "
            << "'" << getFunctionSourceLocFile(Fptr) << "', "
            << "'" << getFunctionSourceLocStart(Fptr) << "', "
            << "'" << getFunctionSourceLocEnd(Fptr) << "', "
            << "'" << getFunctionDirectory(Fptr) << "'"
            << "]\n";
    }
    
    // -------------------------------------------------------------------------\

    ofs.close();

#if LLVM_VERSION_MAJOR >= 13  // 11			/* use new pass manager */
    return PA;
#else
    return true;
#endif
}


//char CallGraphPass::ID = 0;

static RegisterPass<CallGraphPass> X("callgraph", "CallGraph Generation");

static void registerPass(const PassManagerBuilder &,
                         legacy::PassManagerBase &PM) {
  PM.add(new CallGraphPass());
}
static RegisterStandardPasses
    RegisterMyPass(PassManagerBuilder::EP_OptimizerLast, registerPass);

static RegisterStandardPasses
    RegisterMyPass0(PassManagerBuilder::EP_EnabledOnOptLevel0, registerPass);
