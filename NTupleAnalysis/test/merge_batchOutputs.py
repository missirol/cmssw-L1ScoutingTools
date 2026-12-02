#!/usr/bin/env python3
"""merge outputs of batch jobs"""
import os
import argparse
import glob
import array
import re
import ROOT

from L1ScoutingTools.NTupleAnalysis.common import *

#### main
if __name__ == '__main__':
   ### args --------------
   parser = argparse.ArgumentParser(description=__doc__)

   parser.add_argument('-i', '--inputs', nargs='+', required=True,
                       help='path to input file(s)')

   parser.add_argument('-o', '--output', action='store', required=True,
                       help='path to output directory')

   parser.add_argument('-p', '--output-postfix', action='store', default=None,
                       help='postfix of output file name')

   parser.add_argument('-m', '--match-regexes', nargs='+', default=['^(.*)__[0-9]+$'],
                       help='Ordered list of regex expressions to extract the basename of the output file from the name of the input file')

   parser.add_argument('-x', '--match-index', type=int, default=1,
                       help='Regex-match group index corresponding to the basename of the output file')

   parser.add_argument('-l', '--level', action='store', type=int, default=0,
                       help='level of directory depth in output directory')

   parser.add_argument('-v', '--verbose', action='store_true', default=False,
                       help='enable verbose mode')

   parser.add_argument('-d', '--dry-run', action='store_true', default=False,
                       help='enable dry-run mode')

   opts, opts_unknown = parser.parse_known_args()
   ### -------------------

   log_prx = os.path.basename(__file__)+' -- '

   ROOT.gROOT.SetBatch()

   ROOT.gErrorIgnoreLevel = ROOT.kWarning

   ### args validation ---
   if opts.level < 0:
       KILL(log_prx+'negative level of directory depth in output directory (must be >=0) [-l]: '+str(opts.level))

   # inputs
   INPUT_FILES = []

   for i_inpf in opts.inputs:
       i_inpf_ls = glob.glob(i_inpf)
       for i_inpf_2 in i_inpf_ls:
           if os.path.isfile(i_inpf_2):
              INPUT_FILES += [os.path.abspath(os.path.realpath(i_inpf_2))]

   INPUT_FILES = sorted(list(set(INPUT_FILES)))

   if len(INPUT_FILES) == 0:
       KILL(log_prx+'empty list of input files')

   re_compiles = [re.compile(match_regex) for match_regex in opts.match_regexes]

   # outputs
   outputs_dict = {}

   for i_input in INPUT_FILES:

       output_name_pieces = None
       for re_compile in re_compiles:
           try:
               re_match = re_compile.match(i_input)
               output_name_pieces = [re_match.group(opts.match_index)]
               break
           except:
               pass

       if output_name_pieces == None:
           KILL(log_prx + f'input file name with invalid format: {i_input}')

       output_dirname = os.path.dirname(i_input)
       while opts.level >= len(output_name_pieces):
          output_name_pieces.insert(0, os.path.basename(output_dirname))
          output_dirname = os.path.dirname(output_dirname)

       output_name = '/'.join(output_name_pieces)

       if opts.output_postfix != None:
          output_name += opts.output_postfix

       if output_name not in outputs_dict:
          outputs_dict[output_name] = []

       outputs_dict[output_name] += [i_input]

   for i_output in sorted(outputs_dict.keys()):

       i_output_path = opts.output+'/'+i_output+'.root'
       if os.path.exists(i_output_path):
          KILL(log_prx+'target output file already exists: '+i_output_path)

       i_output_dirpath = os.path.dirname(i_output_path)
       EXE('mkdir -p '+i_output_dirpath, verbose=opts.verbose, dry_run=opts.dry_run)

       if len(outputs_dict[i_output]) == 1:

          if opts.verbose:
             print(colored_text('['+i_output+']', ['1', '93']), 'copying the only input file')

          EXE('cp '+outputs_dict[i_output][0]+' '+i_output_path, verbose=opts.verbose, dry_run=opts.dry_run)

       elif not opts.dry_run:

          if opts.verbose:
             print(colored_text('['+i_output+']', ['1', '93']), 'attempting to merge', len(outputs_dict[i_output]), 'input files')

          i_input_files = outputs_dict[i_output].sort()

          i_merger = ROOT.TFileMerger(False, True)
          i_merger.OutputFile(i_output_path)
          for _tmp in outputs_dict[i_output]:
              i_merger.AddFile(_tmp)

          if i_merger.HasCompressionChange():
             print(colored_text('[output='+i_output_path+']', ['1']), 'compression-level of output file differs from that of input files, merging will be slower')

          ret = i_merger.Merge()
          if not ret:
             WARNING(log_prx+'TFileMerger::Merge() did not succeed for sample "'+i_output+'"')

       print(colored_text('[output]', ['1','92']), os.path.relpath(i_output_path))
