//@category LIBERO
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import java.io.*;
import java.util.*;
public class Review23 extends GhidraScript {
 public void run() throws Exception {
  var digest=HexFormat.of().formatHex(java.security.MessageDigest.getInstance("SHA-256").digest(getBytes(toAddr(0x08000000),196608)));
  if (!digest.equals("d07a0346c046f3e053f263b88f0142416b8a6fdc77689bdce63cb2daacc2c0e5")) throw new IOException("Unexpected FLASH digest");
  File dir=askDirectory("Choose an empty export directory","Export");
  if (!dir.isDirectory() || dir.list() == null || dir.list().length != 0) throw new IOException("Select an empty directory");
  try(var w=new PrintWriter(new File(dir,"data.tsv"))){
 for(var d:currentProgram.getListing().getDefinedData(true))w.println(d.getAddress()+"\t"+d.getLength()+"\t"+d.getDataType().getName());
 }
 try(var w=new PrintWriter(new File(dir,"meta.tsv"))){
 for(var f:currentProgram.getFunctionManager().getFunctions(true))w.println(f.getEntryPoint()+"\t"+f.getSignature().getPrototypeString()+"\t"+f.getSignatureSource()+"\t"+f.hasNoReturn());
 }
 try(var out=new PrintWriter(new File(dir,"hash.txt"))){out.println(java.util.HexFormat.of().formatHex(java.security.MessageDigest.getInstance("SHA-256").digest(getBytes(toAddr(0x08000000),196608))));}
 var de=new DecompInterface();de.openProgram(currentProgram);
  try(var c=new PrintWriter(new File(dir,"pseudo.c"));var ix=new PrintWriter(new File(dir,"functions.tsv"));var ls=new PrintWriter(new File(dir,"listing.tsv"));var refs=new PrintWriter(new File(dir,"calls.tsv"))){
   for(var it=currentProgram.getListing().getInstructions(true);it.hasNext();){
    var i=it.next();var a=i.getAddress(); var fn=getFunctionContaining(a);
    ls.println(a+"\t"+i.getLength()+"\t"+(fn==null?"-":fn.getName())+"\t"+i);
    if(i.getFlowType().isCall())for(var t:i.getFlows())refs.println(a+"\t"+(fn==null?"-":fn.getName())+"\t"+t);
   }
   for(var it=currentProgram.getFunctionManager().getFunctions(true);it.hasNext();){
    var fn=it.next();var a=fn.getEntryPoint();var res=de.decompileFunction(fn,15,monitor);
    String src=res.decompileCompleted()&&res.getDecompiledFunction()!=null?res.getDecompiledFunction().getC():"";
    if(src.isBlank()){StringBuilder buf=new StringBuilder();for(var it2=currentProgram.getListing().getInstructions(fn.getBody(),true);it2.hasNext();){var ins=it2.next();buf.append("// "+ins.getAddress()+" "+ins+"\n");for(var op:ins.getPcode())buf.append("  "+op+"\n");} try(var out=new PrintWriter(new File(dir,a+".pcode"))){out.print(buf);}}
    String status=src.isBlank()?"FAIL":src.contains("WARNING")?"WARN":"OK";
    ix.println(a+"\t"+fn.getName()+"\t"+fn.getBody().getNumAddresses()+"\t"+status);
    c.println("/* @"+a+" "+fn.getName()+" "+status+" */");c.println(src.isBlank()?"/* "+res.getErrorMessage()+" */":src);
   }
  }finally{de.dispose();println("REVIEW DONE");}
 }
}

