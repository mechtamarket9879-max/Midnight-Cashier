
# Pipe rendered game frames directly through FFmpeg, then add the game's audio.
from pathlib import Path
import subprocess as sp, re, io, imageio_ffmpeg as ff, zxingcpp, base64
from PIL import Image
cmd=[ff.get_ffmpeg_exe(),'-nostdin','-loglevel','error','-y']
out=Path('build/MidnightCashier-Story.mp4')
with sp.Popen(['build/reel.exe'],stdout=sp.PIPE,stderr=sp.PIPE) as play:
    encoded=sp.run(cmd+['-f','rawvideo','-pixel_format','bgra','-video_size','1280x720','-framerate','30','-i','pipe:0','-threads','5','-c:v','libx264','-preset','veryfast','-crf','17','-pix_fmt','yuv420p','build/game.mp4'],stdin=play.stdout)
    play.stdout.close()
    log=play.stderr.read().decode('ascii',errors='ignore')
    assert play.wait()==encoded.returncode==0,log
frames=int(re.search(r'frames=(\d+)',log)[1])
assert frames<5400
sp.run(cmd+['-i','build/game.mp4','-f','s16le','-ar','22050','-ac','1','-i','build/scene.pcm','-c:v','copy','-c:a','aac','-b:a','112k','-af',f'afade=t=out:st={frames/30-1.5}:d=1.5','-ar','44100','-movflags','+faststart',str(out)],check=True)
offset=int(re.search(r'qr=(\d+)',log)[1])
def readqr(i):
    data=sp.check_output(cmd+['-ss',str(i/30),'-i',str(out),'-frames:v','1','-f','image2pipe','-vcodec','png','pipe:1'])
    return zxingcpp.read_barcode(Image.open(io.BytesIO(data))).text
first,second=readqr(offset+80),readqr(offset+240)
assert first.split('&memo.1=')[0]==second and '&memo.1=' not in second
print('QR from video',base64.urlsafe_b64decode(first.split('memo.1=')[1]), 'redaction OK')
count,duration=ff.count_frames_and_secs(str(out))
assert count==frames and duration<180
print('Video:',out,count,duration,out.stat().st_size)
