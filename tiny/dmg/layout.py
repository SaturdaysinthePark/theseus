# How the window of the disk image looks: size, icons in place, and the picture behind them. layout.py /Volumes/Theseus
import sys
from ds_store import DSStore
from mac_alias import Alias
v=sys.argv[1]
with DSStore.open(v+'/.DS_Store','w+') as d:
    d['.']['bwsp']={'ShowStatusBar':False,'ShowPathbar':False,'ShowToolbar':False,'ShowTabView':False,'ShowSidebar':False,'ContainerShowSidebar':False,'WindowBounds':'{{300, 220}, {640, 428}}'}
    d['.']['icvp']={'viewOptionsVersion':1,'backgroundType':2,'backgroundImageAlias':Alias.for_file(v+'/.background/back.tiff').to_bytes(),'backgroundColorRed':1.0,'backgroundColorGreen':1.0,'backgroundColorBlue':1.0,'iconSize':112.0,'textSize':14.0,'gridSpacing':100.0,'gridOffsetX':0.0,'gridOffsetY':0.0,'labelOnBottom':True,'showIconPreview':True,'showItemInfo':False,'arrangeBy':'none'}
    d['.']['vSrn']=('long',1)
    d['Theseus.app']['Iloc']=(180,226); d['Applications']['Iloc']=(460,226)
