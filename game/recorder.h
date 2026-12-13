// Alternate film back for vertical recording. The same geometry, camera,
// animation clock and lighting go through the renderer at 1080 x 1920.
struct Movie{
 AVAssetWriter *writer=nil;
 AVAssetWriterInput *track=nil;
 AVAssetWriterInputPixelBufferAdaptor *pool=nil;
 Tex col=nil,z=nil,mirror=nil,mirrorZ=nil,image=nil;
 bool active=false,busy=false;
 int64_t frame=-1;
 float origin=0;
 int width=1080,height=1920;
 bool start(NSString *dest,float time){
  if(active||busy)return false;
  NSError *err=nil;
  auto url=[NSURL fileURLWithPath:dest];
  writer=[AVAssetWriter assetWriterWithURL:url fileType:AVFileTypeMPEG4 error:&err];
  NSDictionary *enc=@{AVVideoAverageBitRateKey:@(width*height>2100000?43500000:20500000),AVVideoMaxKeyFrameIntervalKey:@30,AVVideoExpectedSourceFrameRateKey:@30,AVVideoAllowFrameReorderingKey:@NO};
  NSDictionary *opts=@{AVVideoCodecKey:AVVideoCodecTypeH264,AVVideoWidthKey:@(width),AVVideoHeightKey:@(height),AVVideoCompressionPropertiesKey:enc};
  track=[AVAssetWriterInput assetWriterInputWithMediaType:AVMediaTypeVideo outputSettings:opts];
  track.expectsMediaDataInRealTime=YES;
  pool=[AVAssetWriterInputPixelBufferAdaptor assetWriterInputPixelBufferAdaptorWithAssetWriterInput:track sourcePixelBufferAttributes:@{(id)kCVPixelBufferPixelFormatTypeKey:@(kCVPixelFormatType_32BGRA),(id)kCVPixelBufferWidthKey:@(width),(id)kCVPixelBufferHeightKey:@(height)}];
  if(!writer||![writer canAddInput:track])return false;
  [writer addInput:track];
  if(![writer startWriting])return false;
  [writer startSessionAtSourceTime:kCMTimeZero];
  if(!col){
   col=makeTex(width,height,HDR);z=makeTex(width,height,DEP);
   mirror=makeTex(width/2,height/2,HDR);mirrorZ=makeTex(width/2,height/2,DEP);
   image=makeTex(width,height,OUT,true);
  }
  active=true;frame=-1;origin=time;return true;
 }
 void finish(bool notify=true){
  if(!active)return;
  active=false;busy=true;
  if(frame<0){[writer cancelWriting];busy=false;return;}
  [track markAsFinished];[writer endSessionAtSourceTime:CMTimeMake(frame+1,30)];
  [writer finishWritingWithCompletionHandler:^{
    dispatch_async(dispatch_get_main_queue(),^{
      if(notify)notice(writer.status==AVAssetWriterStatusCompleted?@"竖屏已保存到「影片 / 蜀南竹海」":@"保存失败，请检查可用空间");
      busy=false;
    });
  }];
 }
 void wait(){
  while(busy)[NSRunLoop.currentRunLoop runUntilDate:[NSDate dateWithTimeIntervalSinceNow:.01]];
 }
 void tick(Shot cam,float time,int forced=-1){
  if(!active)return;
  int64_t next=forced>=0?forced:(frame<0?0:llround(30.*(time-origin)));
  if(next<=frame)return;
  if(writer.status==AVAssetWriterStatusFailed){active=false;notice(@"无法继续录制，请检查磁盘");return;}
  if(forced>=0)for(int i=0;i<2000&&!track.readyForMoreMediaData;i++)usleep(1000);
  if(!track.readyForMoreMediaData)return;
  CVPixelBufferRef pix=nullptr;
  if(!pool.pixelBufferPool||CVPixelBufferPoolCreatePixelBuffer(kCFAllocatorDefault,pool.pixelBufferPool,&pix)!=kCVReturnSuccess)return;
  CVPixelBufferLockBaseAddress(pix,0);
  int w=W,h=H;
  auto flip=[&](){swap(color,col);swap(depth,z);swap(refl,mirror);swap(reflDepth,mirrorZ);swap(output,image);};
  W=width;H=height;flip();render(cam,time);
  [output getBytes:CVPixelBufferGetBaseAddress(pix) bytesPerRow:CVPixelBufferGetBytesPerRow(pix) fromRegion:MTLRegionMake2D(0,0,W,H) mipmapLevel:0];
  flip();W=w;H=h;CVPixelBufferUnlockBaseAddress(pix,0);
  bool ok=[pool appendPixelBuffer:pix withPresentationTime:CMTimeMake(next,30)];CVPixelBufferRelease(pix);
  if(ok)frame=next;
  else{finish();notice(@"写入失败，已结束录制");}
 }
} movie;
void recordMovie(){
 if(movie.busy){notice(@"正在写入上一段录像");return;}
 if(movie.active){movie.finish();return;}
 NSString *dirpath=[NSHomeDirectory() stringByAppendingPathComponent:@"Movies/蜀南竹海"];
 [[NSFileManager defaultManager]createDirectoryAtPath:dirpath withIntermediateDirectories:YES attributes:nil error:nil];
 NSString *name=[NSString stringWithFormat:@"竹海漫游_%lld.mp4",(long long)(CFAbsoluteTimeGetCurrent()*1000)];
 if(movie.start([dirpath stringByAppendingPathComponent:name],actor.clock))notice(@"开始录制竖屏　·　再按 G 保存无声画面");
 else notice(@"无法录制，请检查影片文件夹");
}
