function absPath = install_d(filePath)
  % Ensure parent directory exists and return absolute file path.

  parentDir = fileparts(filePath);

  if ~exist(parentDir, 'dir')
      mkdir(parentDir);
  end

  absPath = fullfile(pwd, filePath);
end
